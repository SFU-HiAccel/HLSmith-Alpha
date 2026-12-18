#include "kernel.h"
#include <hls_stream.h>

// 2-D output-stationary PE grid of R x C = 4 x 40 PEs; every PE holds 8 MAC lanes
// (= 1280 fp32 MACs). PE(r,c) owns 64 rows x 2 cols of the output tile:
//   rows i = r*64 + ts*8 + lane (ts = 0..7, lane = 0..7), cols j = c*2 + b.
// Each lane keeps 16 accumulators (8 ts x 2 b) in a rotating shift register, so the
// fadd recurrence (distance 16) never limits II=1.
// A vectors (8 lanes) flow east through the row of PEs, B words flow south through
// the column; results are drained north through per-column drain nodes to the store.
#define R 4
#define C 40
#define LN 8
#define TS 8
#define RJ 2
#define MI (R * LN * TS)   // 256 rows per tile
#define MJ (C * RJ)        // 80 cols per tile
#define ITILES (I / MI)    // 4
#define JTILES ((J + MJ - 1) / MJ)  // 13 (last tile: 64 valid cols)
#define NT (ITILES * JTILES)
#define KC 64
#define KB (K / KC)
#define NBLK (NT * KB)
#define KS K
#define NCYC ((NT * KS + 1) * 16)

struct vec16 {
  float v[16];
};
struct vec8 {
  float v[LN];
};

static void load_a(const data_t A[I][K], hls::stream<vec16> a_beat[R]) {
#pragma HLS INLINE off
  // beats are interleaved over the R feeders (chain index fastest) so every feeder
  // FIFO is filled at the rate its feeder consumes (1 beat / 4 cycles)
  int c = 0, q = 0, rl = 0, kb = 0, tj = 0, ti = 0;
  const int TOT = NT * KB * MI * 4;
  for (int n = 0; n < TOT; n++) {
#pragma HLS PIPELINE II=1
    vec16 w;
    int row = ti * MI + c * (MI / R) + rl;
    int kbase = kb * KC + q * 16;
    for (int l = 0; l < 16; l++) {
#pragma HLS UNROLL
      w.v[l] = A[row][kbase + l];
    }
    for (int s = 0; s < R; s++) {
#pragma HLS UNROLL
      if (s == c) a_beat[s].write(w);
    }
    if (c == R - 1) {
      c = 0;
      if (q == 3) {
        q = 0;
        if (rl == MI / R - 1) {
          rl = 0;
          if (kb == KB - 1) {
            kb = 0;
            if (tj == JTILES - 1) {
              tj = 0;
              ti++;
            } else
              tj++;
          } else
            kb++;
        } else
          rl++;
      } else
        q++;
    } else
      c++;
  }
}

static void load_b(const data_t B[J][K], hls::stream<vec16> b_beat[C]) {
#pragma HLS INLINE off
  int q = 0, bb = 0, c = 0, kb = 0, tj = 0, ti = 0;
  const int TOT = NT * KB * MJ * 4;
  for (int n = 0; n < TOT; n++) {
#pragma HLS PIPELINE II=1
    vec16 w;
    int row = tj * MJ + c * RJ + bb;
    int kbase = kb * KC + q * 16;
    bool ok = row < J;
    for (int l = 0; l < 16; l++) {
#pragma HLS UNROLL
      w.v[l] = ok ? B[row][kbase + l] : 0.0f;
    }
    for (int s = 0; s < C; s++) {
#pragma HLS UNROLL
      if (s == c) b_beat[s].write(w);
    }
    if (q == 3) {
      q = 0;
      if (bb == RJ - 1) {
        bb = 0;
        if (c == C - 1) {
          c = 0;
          if (kb == KB - 1) {
            kb = 0;
            if (tj == JTILES - 1) {
              tj = 0;
              ti++;
            } else
              tj++;
          } else
            kb++;
        } else
          c++;
      } else
        bb++;
    } else
      q++;
  }
}

// A feeder: ping-pong block buffer, one 8-lane vector every 2 cycles
static void feed_a(hls::stream<vec16> &in, hls::stream<vec8> &out) {
#pragma HLS INLINE off
  vec16 buf0[LN][TS * 4], buf1[LN][TS * 4];
#pragma HLS ARRAY_PARTITION variable=buf0 complete dim=1
#pragma HLS ARRAY_PARTITION variable=buf1 complete dim=1
#pragma HLS BIND_STORAGE variable=buf0 type=ram_2p impl=lutram
#pragma HLS BIND_STORAGE variable=buf1 type=ram_2p impl=lutram
#pragma HLS DEPENDENCE variable=buf0 inter false
#pragma HLS DEPENDENCE variable=buf1 inter false
  for (int n = 0; n < (NBLK + 1) * 1024; n++) {
#pragma HLS PIPELINE II=1
    int p = n >> 10, m = n & 1023;
    if (!(m & 1)) {
      if (p >= 1) {
        int e = m >> 1;
        int kk = e >> 3, ts = e & 7;
        int addr = ts * 4 + (kk >> 4);
        int w = kk & 15;
        vec8 o;
        for (int l = 0; l < LN; l++) {
#pragma HLS UNROLL
          vec16 line = ((p - 1) & 1) ? buf1[l][addr] : buf0[l][addr];
          o.v[l] = line.v[w];
        }
        out.write(o);
      }
    }
    if ((m & 3) == 1) {
      if (p < NBLK) {
        int f = m >> 2;  // 0..255
        int rr = f >> 2, q = f & 3;
        int lane = rr & 7, ts = rr >> 3;
        vec16 w = in.read();
        for (int l = 0; l < LN; l++) {
#pragma HLS UNROLL
          if (l == lane) {
            if (p & 1)
              buf1[l][ts * 4 + q] = w;
            else
              buf0[l][ts * 4 + q] = w;
          }
        }
      }
    }
  }
}

// B feeder: 2 words per k-step
static void feed_b(hls::stream<vec16> &in, hls::stream<float> &out) {
#pragma HLS INLINE off
  float buf0[RJ][KC], buf1[RJ][KC];
#pragma HLS BIND_STORAGE variable=buf0 type=ram_2p impl=lutram
#pragma HLS BIND_STORAGE variable=buf1 type=ram_2p impl=lutram
#pragma HLS DEPENDENCE variable=buf0 inter false
#pragma HLS DEPENDENCE variable=buf1 inter false
  vec16 cur;
  for (int n = 0; n < (NBLK + 1) * 1024; n++) {
#pragma HLS PIPELINE II=1
    int p = n >> 10, m = n & 1023;
    int t = m & 15, kk = m >> 4;
    if (t < 2) {
      if (p >= 1) {
        float x = ((p - 1) & 1) ? buf1[t][kk] : buf0[t][kk];
        out.write(x);
      }
    }
    if ((m & 7) == 4) {
      int f = m >> 3;  // 0..127
      if (p < NBLK) {
        if ((f & 15) == 0) cur = in.read();
        float x = cur.v[f & 15];
        if (p & 1)
          buf1[f >> 6][f & 63] = x;
        else
          buf0[f >> 6][f & 63] = x;
      }
    }
  }
}

static void pe(hls::stream<vec8> &a_in, hls::stream<vec8> &a_out,
               hls::stream<float> &b_in, hls::stream<float> &b_out,
               hls::stream<vec8> &res) {
#pragma HLS INLINE off
  float sr[LN][16];
#pragma HLS ARRAY_PARTITION variable=sr complete dim=0
  float bbuf[2];
#pragma HLS ARRAY_PARTITION variable=bbuf complete
  vec8 areg;
  for (int l = 0; l < LN; l++) {
#pragma HLS UNROLL
    areg.v[l] = 0;
    for (int i = 0; i < 16; i++) {
#pragma HLS UNROLL
      sr[l][i] = 0;
    }
  }
  bbuf[0] = 0;
  bbuf[1] = 0;
  for (int n = 0; n < NCYC; n++) {
#pragma HLS PIPELINE II=1
    int t = n & 15;
    int s = n >> 4;
    bool valid = s < NT * KS;
    bool first = (s & (KS - 1)) == 0;
    if (valid) {
      if (!(t & 1)) {
        areg = a_in.read();
        a_out.write(areg);
      }
      if (t < 2) {
        float bv = b_in.read();
        bbuf[t] = bv;
        b_out.write(bv);
      }
    }
    vec8 x;
    for (int l = 0; l < LN; l++) {
#pragma HLS UNROLL
      x.v[l] = sr[l][15];
    }
    if (first) {
      if (s > 0) res.write(x);
      for (int l = 0; l < LN; l++) {
#pragma HLS UNROLL
        x.v[l] = 0;
      }
    }
    float bsel = bbuf[t & 1];
    for (int l = 0; l < LN; l++) {
#pragma HLS UNROLL
      float prod = areg.v[l] * bsel;
      float y = x.v[l];
#pragma HLS BIND_OP variable=y op=fadd impl=dsp
      if (valid) y = x.v[l] + prod;
      for (int i = 15; i > 0; i--) {
#pragma HLS UNROLL
        sr[l][i] = sr[l][i - 1];
      }
      sr[l][0] = y;
    }
  }
}

static void drain_first(hls::stream<vec8> &own, hls::stream<vec8> &out) {
#pragma HLS INLINE off
  for (int n = 0; n < NT * 16; n++) {
#pragma HLS PIPELINE II=1
    out.write(own.read());
  }
}

static void drain_mid(hls::stream<vec8> &own, hls::stream<vec8> &in,
                      hls::stream<vec8> &out, int nup) {
#pragma HLS INLINE off
  int per = 16 + nup;
  int m = 0;
  for (int n = 0; n < NT * per; n++) {
#pragma HLS PIPELINE II=1
    vec8 x;
    if (m < 16)
      x = own.read();
    else
      x = in.read();
    out.write(x);
    if (m == per - 1)
      m = 0;
    else
      m++;
  }
}

static void sink_a(hls::stream<vec8> &in) {
#pragma HLS INLINE off
  for (int n = 0; n < NT * KS * TS; n++) {
#pragma HLS PIPELINE II=1
    in.read();
  }
}
static void sink_b(hls::stream<float> &in) {
#pragma HLS INLINE off
  for (int n = 0; n < NT * KS * RJ; n++) {
#pragma HLS PIPELINE II=1
    in.read();
  }
}

static void store(hls::stream<vec8> dr[C], data_t Cm[I][J]) {
#pragma HLS INLINE off
  for (int ti = 0; ti < ITILES; ti++) {
    for (int tj = 0; tj < JTILES; tj++) {
      for (int r = 0; r < R; r++) {
        for (int ts = 0; ts < TS; ts++) {
          float row[LN][MJ];
#pragma HLS ARRAY_PARTITION variable=row complete dim=0
          for (int b = 0; b < RJ; b++) {
#pragma HLS PIPELINE II=1
            for (int c = 0; c < C; c++) {
#pragma HLS UNROLL
              vec8 v = dr[c].read();
              for (int l = 0; l < LN; l++) {
#pragma HLS UNROLL
                row[l][c * RJ + b] = v.v[l];
              }
            }
          }
          for (int l = 0; l < LN; l++) {
            int i = ti * MI + r * (LN * TS) + ts * LN + l;
            for (int xb = 0; xb < MJ / 16; xb++) {
#pragma HLS PIPELINE II=1
              int jb = tj * (MJ / 16) + xb;
              if (jb * 16 < J) {
                for (int e = 0; e < 16; e++) {
#pragma HLS UNROLL
                  Cm[i][jb * 16 + e] = row[l][xb * 16 + e];
                }
              }
            }
          }
        }
      }
    }
  }
}

extern "C" void autosa_mm(data_t A[I][K], data_t B[J][K], data_t Cm[I][J]) {
#pragma HLS INTERFACE m_axi port=A offset=slave bundle=gmem_a max_widen_bitwidth=512 num_read_outstanding=64 max_read_burst_length=16
#pragma HLS INTERFACE m_axi port=B offset=slave bundle=gmem_b max_widen_bitwidth=512 num_read_outstanding=64 max_read_burst_length=16
#pragma HLS INTERFACE m_axi port=Cm offset=slave bundle=gmem_c max_widen_bitwidth=512
#pragma HLS INTERFACE s_axilite port=A bundle=control
#pragma HLS INTERFACE s_axilite port=B bundle=control
#pragma HLS INTERFACE s_axilite port=Cm bundle=control
#pragma HLS INTERFACE s_axilite port=return bundle=control
#pragma HLS DATAFLOW

  hls::stream<vec16> a_beat[R];
  hls::stream<vec16> b_beat[C];
  hls::stream<vec8> aw[R][C + 1];
  hls::stream<float> bw[R + 1][C];
  hls::stream<vec8> res[R][C];
  hls::stream<vec8> dr[R][C];
#pragma HLS STREAM variable=a_beat depth=32
#pragma HLS STREAM variable=b_beat depth=16
#pragma HLS STREAM variable=aw depth=2
#pragma HLS STREAM variable=bw depth=2
#pragma HLS STREAM variable=res depth=16
#pragma HLS STREAM variable=dr depth=2
#pragma HLS BIND_STORAGE variable=a_beat type=fifo impl=lutram
#pragma HLS BIND_STORAGE variable=b_beat type=fifo impl=lutram

  load_a(A, a_beat);
  load_b(B, b_beat);
  for (int r = 0; r < R; r++) {
#pragma HLS UNROLL
    feed_a(a_beat[r], aw[r][0]);
  }
  for (int c = 0; c < C; c++) {
#pragma HLS UNROLL
    feed_b(b_beat[c], bw[0][c]);
  }
  for (int r = 0; r < R; r++) {
#pragma HLS UNROLL
    for (int c = 0; c < C; c++) {
#pragma HLS UNROLL
      pe(aw[r][c], aw[r][c + 1], bw[r][c], bw[r + 1][c], res[r][c]);
    }
  }
  for (int r = 0; r < R; r++) {
#pragma HLS UNROLL
    sink_a(aw[r][C]);
  }
  for (int c = 0; c < C; c++) {
#pragma HLS UNROLL
    sink_b(bw[R][c]);
  }
  for (int r = R - 1; r >= 0; r--) {
#pragma HLS UNROLL
    for (int c = 0; c < C; c++) {
#pragma HLS UNROLL
      if (r == R - 1)
        drain_first(res[r][c], dr[r][c]);
      else
        drain_mid(res[r][c], dr[r + 1][c], dr[r][c], (R - 1 - r) * 16);
    }
  }
  store(dr[0], Cm);
}
