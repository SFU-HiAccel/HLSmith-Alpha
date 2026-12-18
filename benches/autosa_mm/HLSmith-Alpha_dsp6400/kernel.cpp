#include "kernel.h"
#include "hls_stream.h"

// Output-stationary design: 16x16 output tile x 5-wide k vector per cycle
// (1280 fp32 MACs/cycle = 6400 DSP). Loop order: for B group (8 tiles of 16
// rows) { for A row block (16 rows) { 8 tiles interleaved over k } }.
// The B group (double buffered) stays on chip while A is re-streamed 8 times,
// so compute starts after only one B group (8192 beats) has been loaded.
// Task-level pipeline: rd_A/rd_B -> transposer -> compute -> store.
#define KK 205       // ceil(1024/5)
#define GD (8 * KK)  // B group depth (1640)
#define NBLK 512     // 8 groups x 64 row blocks
#define BLKIT (8 * KK)

struct Beat { data_t w[16]; };
struct Vec80 { data_t v[16][5]; };

static void rd_A(const data_t *src, hls::stream<Beat> &out) {
  for (int g = 0; g < 8; g++)
    for (int i = 0; i < 65536; i++) {
#pragma HLS pipeline II = 1
      Beat b;
      for (int w = 0; w < 16; w++) {
#pragma HLS unroll
        b.w[w] = src[i * 16 + w];
      }
      out.write(b);
    }
}

static void rd_B(const data_t *src, hls::stream<Beat> &out) {
  for (int i = 0; i < 65536; i++) {
#pragma HLS pipeline II = 1
    Beat b;
    for (int w = 0; w < 16; w++) {
#pragma HLS unroll
      b.w[w] = src[i * 16 + w];
    }
    out.write(b);
  }
}

template <int NB>
static void transposer(hls::stream<Beat> &in, hls::stream<Vec80> &out) {
  data_t Bt[2][16][1024];
#pragma HLS array_partition variable = Bt complete dim = 1
#pragma HLS array_partition variable = Bt complete dim = 2
#pragma HLS array_partition variable = Bt cyclic factor = 16 dim = 3
#pragma HLS bind_storage variable = Bt type = ram_2p impl = lutram
  for (int idx = 0; idx < (NB + 1) * 1024; idx++) {
#pragma HLS pipeline II = 1
    int blk = idx >> 10, i = idx & 1023;
    if (blk < NB) {
      Beat b = in.read();
      int r = i >> 6, o = (i & 63) * 16;
      for (int w = 0; w < 16; w++) {
#pragma HLS unroll
        Bt[blk & 1][r][o + w] = b.w[w];
      }
    }
    if (blk >= 1 && i < KK) {
      Vec80 v;
      for (int r = 0; r < 16; r++)
        for (int p = 0; p < 5; p++) {
#pragma HLS unroll
          int k = i * 5 + p;
          v.v[r][p] = (k < 1024) ? Bt[(blk - 1) & 1][r][k] : (data_t)0;
        }
      out.write(v);
    }
  }
}

static void compute(hls::stream<Vec80> &sA, hls::stream<Vec80> &sB,
                    hls::stream<Beat> sC[16]) {
  data_t Bb[2][16][5][GD];
#pragma HLS array_partition variable = Bb complete dim = 1
#pragma HLS array_partition variable = Bb complete dim = 2
#pragma HLS array_partition variable = Bb complete dim = 3
#pragma HLS bind_storage variable = Bb type = ram_2p impl = bram
  data_t Ab[2][16][5][KK];
#pragma HLS array_partition variable = Ab complete dim = 1
#pragma HLS array_partition variable = Ab complete dim = 2
#pragma HLS array_partition variable = Ab complete dim = 3
#pragma HLS bind_storage variable = Ab type = ram_2p impl = bram

  for (int i = 0; i < GD; i++) {
#pragma HLS pipeline II = 1
    Vec80 v = sB.read();
    for (int r = 0; r < 16; r++)
      for (int p = 0; p < 5; p++) {
#pragma HLS unroll
        Bb[0][r][p][i] = v.v[r][p];
      }
  }
  for (int i = 0; i < KK; i++) {
#pragma HLS pipeline II = 1
    Vec80 v = sA.read();
    for (int r = 0; r < 16; r++)
      for (int p = 0; p < 5; p++) {
#pragma HLS unroll
        Ab[0][r][p][i] = v.v[r][p];
      }
  }

  data_t sr[8][16][16];
#pragma HLS array_partition variable = sr complete dim = 0
  int blk = 0, kk = 0, t = 0, n = 0, g = 0;
  for (int it = 0; it < NBLK * BLKIT; it++) {
#pragma HLS pipeline II = 1
    int jg = blk >> 6;
    int cur = blk & 1;
    int bcur = jg & 1;
    // prefetch next A block
    if (blk < NBLK - 1 && n < KK) {
      Vec80 v = sA.read();
      for (int r = 0; r < 16; r++)
        for (int p = 0; p < 5; p++) {
#pragma HLS unroll
          Ab[cur ^ 1][r][p][n] = v.v[r][p];
        }
    }
    // prefetch next B group, one vector every 64 iterations
    if (jg < 7 && (g & 31) == 0 && (g >> 5) < GD) {
      Vec80 v = sB.read();
      int bn = g >> 5;
      for (int r = 0; r < 16; r++)
        for (int p = 0; p < 5; p++) {
#pragma HLS unroll
          Bb[bcur ^ 1][r][p][bn] = v.v[r][p];
        }
    }
    data_t a[16][5], b[16][5];
#pragma HLS array_partition variable = a complete dim = 0
#pragma HLS array_partition variable = b complete dim = 0
    for (int r = 0; r < 16; r++)
      for (int p = 0; p < 5; p++) {
#pragma HLS unroll
        a[r][p] = Ab[cur][r][p][kk];
        b[r][p] = Bb[bcur][r][p][t * KK + kk];
      }
    Beat tl[16];
    for (int r = 0; r < 16; r++)
      for (int c = 0; c < 16; c++) {
#pragma HLS unroll
        data_t s = ((a[r][0] * b[c][0] + a[r][1] * b[c][1]) +
                    (a[r][2] * b[c][2] + a[r][3] * b[c][3])) +
                   a[r][4] * b[c][4];
        data_t old = (kk == 0) ? (data_t)0 : sr[7][r][c];
        data_t nw = old + s;
        for (int d = 7; d > 0; d--) {
#pragma HLS unroll
          sr[d][r][c] = sr[d - 1][r][c];
        }
        sr[0][r][c] = nw;
        tl[r].w[c] = nw;
      }
    if (kk == KK - 1)
      for (int r = 0; r < 16; r++) {
#pragma HLS unroll
        sC[r].write(tl[r]);
      }
    n++;
    g++;
    t++;
    if (t == 8) {
      t = 0;
      kk++;
      if (kk == KK) {
        kk = 0;
        n = 0;
        blk++;
        if ((blk & 63) == 0)
          g = 0;
      }
    }
  }
}

static void store(hls::stream<Beat> sC[16], data_t *dst) {
  data_t Cs[16][16][8];
#pragma HLS array_partition variable = Cs complete dim = 1
#pragma HLS array_partition variable = Cs complete dim = 2
#pragma HLS array_partition variable = Cs complete dim = 3
  for (int blk = 0; blk < NBLK; blk++) {
    int ib = blk & 63, jg = blk >> 6;
    for (int T = 0; T < 8; T++) {
#pragma HLS pipeline II = 1
      for (int r = 0; r < 16; r++) {
#pragma HLS unroll
        Beat tl = sC[r].read();
        for (int c = 0; c < 16; c++) {
#pragma HLS unroll
          Cs[r][c][T] = tl.w[c];
        }
      }
    }
    for (int r = 0; r < 16; r++) {
      for (int T = 0; T < 8; T++) {
#pragma HLS pipeline II = 1
        for (int c = 0; c < 16; c++) {
#pragma HLS unroll
          dst[(ib * 16 + r) * 1024 + (jg * 8 + T) * 16 + c] = Cs[r][c][T];
        }
      }
    }
  }
}

extern "C" void autosa_mm(data_t A[I][K], data_t B[J][K], data_t C[I][J]) {
#pragma HLS interface m_axi port = A bundle = gmemA offset = slave max_widen_bitwidth = 512 max_read_burst_length = 64 num_read_outstanding = 16
#pragma HLS interface m_axi port = B bundle = gmemB offset = slave max_widen_bitwidth = 512 max_read_burst_length = 64 num_read_outstanding = 16
#pragma HLS interface m_axi port = C bundle = gmemC offset = slave max_widen_bitwidth = 512 max_write_burst_length = 64 num_write_outstanding = 16
#pragma HLS dataflow
  hls::stream<Beat> bA("bA"), bB("bB");
  hls::stream<Vec80> vA("vA"), vB("vB");
  hls::stream<Beat> tC[16];
#pragma HLS stream variable = bA depth = 64
#pragma HLS stream variable = bB depth = 64
#pragma HLS stream variable = vA depth = 4
#pragma HLS stream variable = vB depth = 256
#pragma HLS stream variable = tC depth = 16
#pragma HLS array_partition variable = tC complete
  rd_A(&A[0][0], bA);
  rd_B(&B[0][0], bB);
  transposer<512>(bA, vA);
  transposer<64>(bB, vB);
  compute(vA, vB, tC);
  store(tC, &C[0][0]);
}
