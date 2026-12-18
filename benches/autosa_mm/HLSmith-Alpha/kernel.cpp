#define AP_INT_MAX_W 4096
#include "kernel.h"
#include <ap_int.h>
#include <hls_stream.h>

// PE grid: TI x TJ = 22 x 64 = 1408 fp32 MACs per cycle (7040 DSP).
// Each PE interleaves R=8 output rows (i = ib*176 + p*22 + ti) so that the
// fp-add loop-carried dependency has distance 8 (shift-register accumulators).
// A is padded to 1056 rows (6 blocks of 176), J=1024 = 16 blocks of 64.
// The loads are streamed into the on-chip buffers inside the compute loop,
// so the compute of tile (0,0) starts after only A block 0 has arrived.
#define TI 22
#define TJ 64
#define R 8
#define NIB 6
#define NJB 16
#define KW 64                       // 512-bit words per row
#define AROWS (NIB * TI * R)        // 1056
#define ADEPTH (NIB * R * KW)       // 3072 words per A bank
#define BDEPTH (NJB * KW)           // 1024 words per B bank
#define TILE (R * 16 * KW)          // 8192 cycles per tile
#define NA (AROWS * KW)             // 67584 A words
#define NB (J * KW)                 // 65536 B words
#define D0 (TI * R * KW + 128)      // start delay: A block 0 + margin
#define NIT (D0 + NIB * NJB * TILE)

typedef ap_uint<512> w_t;
typedef ap_uint<TJ * 32> ow_t;

static inline float u2f(ap_uint<32> u) {
#pragma HLS inline
  union { unsigned i; float f; } c;
  c.i = u;
  return c.f;
}
static inline ap_uint<32> f2u(float f) {
#pragma HLS inline
  union { unsigned i; float f; } c;
  c.f = f;
  return ap_uint<32>(c.i);
}

static void load_A(data_t A[I][K], hls::stream<w_t> &a_s) {
  for (int r = 0; r < I; r++) {
    for (int kk = 0; kk < KW; kk++) {
#pragma HLS pipeline II = 1
      w_t wa;
      for (int q = 0; q < 16; q++) {
#pragma HLS unroll
        wa.range(q * 32 + 31, q * 32) = f2u(A[r][kk * 16 + q]);
      }
      a_s.write(wa);
    }
  }
  for (int r = I; r < AROWS; r++) {
    for (int kk = 0; kk < KW; kk++) {
#pragma HLS pipeline II = 1
      a_s.write(w_t(0));
    }
  }
}

static void load_B(data_t B[J][K], hls::stream<w_t> &b_s) {
  for (int r = 0; r < J; r++) {
    for (int kk = 0; kk < KW; kk++) {
#pragma HLS pipeline II = 1
      w_t wb;
      for (int q = 0; q < 16; q++) {
#pragma HLS unroll
        wb.range(q * 32 + 31, q * 32) = f2u(B[r][kk * 16 + q]);
      }
      b_s.write(wb);
    }
  }
}

static void compute(hls::stream<w_t> &a_s, hls::stream<w_t> &b_s,
                    hls::stream<ow_t> out_s[TI]) {
  static w_t A_buf[TI][ADEPTH];
  static w_t B_buf[TJ][BDEPTH];
#pragma HLS array_partition variable = A_buf complete dim = 1
#pragma HLS array_partition variable = B_buf complete dim = 1
#pragma HLS bind_storage variable = A_buf type = ram_2p impl = uram
#pragma HLS bind_storage variable = B_buf type = ram_2p impl = uram
#pragma HLS dependence variable = A_buf inter false
#pragma HLS dependence variable = B_buf inter false

  float sh[TI][TJ][R];
#pragma HLS array_partition variable = sh complete dim = 0

  int p = 0, kl = 0, kk = 0, jb = 0, ib = 0;
  // load-side write counters
  int a_kk = 0, a_ti = 0, a_q = 0;
  int b_kk = 0, b_row = 0, b_blk = 0;

  for (int it = 0; it < NIT; it++) {
#pragma HLS pipeline II = 1
    const bool act = (it >= D0);
    bool first = (kk == 0 && kl == 0);
    bool last = (kk == KW - 1 && kl == 15);

    float af[TI], bf[TJ];
#pragma HLS array_partition variable = af complete
#pragma HLS array_partition variable = bf complete
    for (int ti = 0; ti < TI; ti++) {
#pragma HLS unroll
      w_t w = A_buf[ti][(ib * R + p) * KW + kk];
      af[ti] = u2f((w >> (kl * 32)).range(31, 0));
    }
    for (int tj = 0; tj < TJ; tj++) {
#pragma HLS unroll
      w_t w = B_buf[tj][jb * KW + kk];
      bf[tj] = u2f((w >> (kl * 32)).range(31, 0));
    }

    float res[TI][TJ];
#pragma HLS array_partition variable = res complete dim = 0
    for (int ti = 0; ti < TI; ti++) {
#pragma HLS unroll
      for (int tj = 0; tj < TJ; tj++) {
#pragma HLS unroll
        float prev = first ? 0.0f : sh[ti][tj][R - 1];
        float nv = prev + af[ti] * bf[tj];
        for (int s = R - 1; s > 0; s--) {
#pragma HLS unroll
          sh[ti][tj][s] = sh[ti][tj][s - 1];
        }
        sh[ti][tj][0] = nv;
        res[ti][tj] = nv;
      }
    }
    if (act && last) {
      for (int ti = 0; ti < TI; ti++) {
#pragma HLS unroll
        ow_t o;
        for (int tj = 0; tj < TJ; tj++) {
#pragma HLS unroll
          o.range(tj * 32 + 31, tj * 32) = f2u(res[ti][tj]);
        }
        out_s[ti].write(o);
      }
    }

    // loads into the on-chip buffers, one A word and one B word per cycle
    if (it < NA) {
      w_t w = a_s.read();
      A_buf[a_ti][a_q * KW + a_kk] = w;
      if (a_kk == KW - 1) {
        a_kk = 0;
        if (a_ti == TI - 1) {
          a_ti = 0;
          a_q++;
        } else {
          a_ti++;
        }
      } else {
        a_kk++;
      }
    }
    if (it < NB) {
      w_t w = b_s.read();
      B_buf[b_row][b_blk * KW + b_kk] = w;
      if (b_kk == KW - 1) {
        b_kk = 0;
        if (b_row == TJ - 1) {
          b_row = 0;
          b_blk++;
        } else {
          b_row++;
        }
      } else {
        b_kk++;
      }
    }

    // compute counters
    if (act) {
      if (p == R - 1) {
        p = 0;
        if (kl == 15) {
          kl = 0;
          if (kk == KW - 1) {
            kk = 0;
            if (jb == NJB - 1) {
              jb = 0;
              ib++;
            } else {
              jb++;
            }
          } else {
            kk++;
          }
        } else {
          kl++;
        }
      } else {
        p++;
      }
    }
  }
}

static void store(hls::stream<ow_t> out_s[TI], data_t *C) {
  for (int ib = 0; ib < NIB; ib++) {
    for (int jb = 0; jb < NJB; jb++) {
      for (int p = 0; p < R; p++) {
        ow_t t[TI];
        for (int ti = 0; ti < TI; ti++) {
#pragma HLS pipeline II = 1
          t[ti] = out_s[ti].read();
        }
        int rem = I - (ib * (TI * R) + p * TI);   // valid rows left
        int nrow = rem >= TI ? TI : (rem > 0 ? rem : 0);
        for (int idx = 0; idx < nrow * (TJ / 16); idx++) {
#pragma HLS pipeline II = 1
          int ti = idx / (TJ / 16);
          int b = idx % (TJ / 16);
          int row = ib * (TI * R) + p * TI + ti;
          for (int q = 0; q < 16; q++) {
#pragma HLS unroll
            C[row * J + jb * TJ + b * 16 + q] =
                u2f(t[ti].range((b * 16 + q) * 32 + 31, (b * 16 + q) * 32));
          }
        }
      }
    }
  }
}

extern "C" void autosa_mm(data_t A[I][K], data_t B[J][K], data_t C[I][J]) {
#pragma HLS interface m_axi port = A offset = slave bundle = gmemA max_widen_bitwidth = 512
#pragma HLS interface m_axi port = B offset = slave bundle = gmemB max_widen_bitwidth = 512
#pragma HLS interface m_axi port = C offset = slave bundle = gmemC max_widen_bitwidth = 512
#pragma HLS dataflow
  hls::stream<w_t> a_s, b_s;
#pragma HLS stream variable = a_s depth = 64
#pragma HLS stream variable = b_s depth = 64
  hls::stream<ow_t> out_s[TI];
#pragma HLS stream variable = out_s depth = 16
  load_A(A, a_s);
  load_B(B, b_s);
  compute(a_s, b_s, out_s);
  store(out_s, &C[0][0]);
}
