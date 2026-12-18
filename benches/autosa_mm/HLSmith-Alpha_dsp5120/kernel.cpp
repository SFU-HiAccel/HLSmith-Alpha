#include "kernel.h"
#include <hls_stream.h>

// 64x64 output tiles; per cycle 8x8 (i,j) pairs x 16 k = 1024 MACs (5120 DSP).
// Single top-level dataflow: load_a / load_b -> compute (owns manual ping-pong
// tile buffers, fills tile t while computing tile t-1) -> store_c.
#define TS 64
#define KB 64  // K/16
#define NT 256 // number of output tiles

struct Word {
  float v[16];
};
struct Block {
  float v[64];
};

static void load_a(data_t A[I][K], hls::stream<Word> &s) {
  for (int t = 0; t < NT; t++) {
    int it = t / 16;
    for (int r = 0; r < TS; r++) {
      for (int kb = 0; kb < KB; kb++) {
#pragma HLS pipeline II=1
        Word w;
        for (int x = 0; x < 16; x++) {
#pragma HLS unroll
          w.v[x] = A[it * TS + r][kb * 16 + x];
        }
        s.write(w);
      }
    }
  }
}

static void load_b(data_t B[J][K], hls::stream<Word> &s) {
  for (int t = 0; t < NT; t++) {
    int jt = t % 16;
    for (int r = 0; r < TS; r++) {
      for (int kb = 0; kb < KB; kb++) {
#pragma HLS pipeline II=1
        Word w;
        for (int x = 0; x < 16; x++) {
#pragma HLS unroll
          w.v[x] = B[jt * TS + r][kb * 16 + x];
        }
        s.write(w);
      }
    }
  }
}

static void compute(hls::stream<Word> &sA, hls::stream<Word> &sB,
                    hls::stream<Block> &sC) {
  float Abuf[8][2 * 8 * KB][16];
  float Bbuf[8][2 * 8 * KB][16];
  float Cbuf[8][8][64];
#pragma HLS array_partition variable=Abuf complete dim=1
#pragma HLS array_partition variable=Abuf complete dim=3
#pragma HLS array_partition variable=Bbuf complete dim=1
#pragma HLS array_partition variable=Bbuf complete dim=3
#pragma HLS array_partition variable=Cbuf complete dim=1
#pragma HLS array_partition variable=Cbuf complete dim=2
#pragma HLS bind_storage variable=Abuf type=ram_2p impl=bram
#pragma HLS bind_storage variable=Bbuf type=ram_2p impl=bram
#pragma HLS bind_storage variable=Cbuf type=ram_2p impl=lutram
#pragma HLS dependence variable=Abuf inter false
#pragma HLS dependence variable=Bbuf inter false
#pragma HLS dependence variable=Cbuf inter false

  for (int n = 0; n < (NT + 1) * 4096; n++) {
#pragma HLS pipeline II=1
    int t = n >> 12;
    int m = n & 4095;
    if (t < NT) {
      Word wa = sA.read();
      Word wb = sB.read();
      int r = m >> 6;
      int addr = (t & 1) * 512 + (r >> 3) * 64 + (m & 63);
      for (int u = 0; u < 8; u++) {
#pragma HLS unroll
        if ((r & 7) == u) {
          for (int x = 0; x < 16; x++) {
#pragma HLS unroll
            Abuf[u][addr][x] = wa.v[x];
            Bbuf[u][addr][x] = wb.v[x];
          }
        }
      }
    }
    if (t >= 1) {
      int cp = (t - 1) & 1;
      int kb = m >> 6;
      int ig = (m >> 3) & 7;
      int jg = m & 7;
      float a[8][16], b[8][16];
#pragma HLS array_partition variable=a complete dim=0
#pragma HLS array_partition variable=b complete dim=0
      for (int u = 0; u < 8; u++) {
#pragma HLS unroll
        for (int x = 0; x < 16; x++) {
#pragma HLS unroll
          a[u][x] = Abuf[u][cp * 512 + ig * 64 + kb][x];
          b[u][x] = Bbuf[u][cp * 512 + jg * 64 + kb][x];
        }
      }
      Block blk;
      for (int ii = 0; ii < 8; ii++) {
#pragma HLS unroll
        for (int jj = 0; jj < 8; jj++) {
#pragma HLS unroll
          float p[16];
          for (int x = 0; x < 16; x++) {
#pragma HLS unroll
            p[x] = a[ii][x] * b[jj][x];
          }
          float s8[8], s4[4], s2[2];
          for (int x = 0; x < 8; x++) {
#pragma HLS unroll
            s8[x] = p[2 * x] + p[2 * x + 1];
          }
          for (int x = 0; x < 4; x++) {
#pragma HLS unroll
            s4[x] = s8[2 * x] + s8[2 * x + 1];
          }
          for (int x = 0; x < 2; x++) {
#pragma HLS unroll
            s2[x] = s4[2 * x] + s4[2 * x + 1];
          }
          float s = s2[0] + s2[1];
          float old = (kb == 0) ? 0.0f : Cbuf[ii][jj][ig * 8 + jg];
          float nv = old + s;
          Cbuf[ii][jj][ig * 8 + jg] = nv;
          blk.v[ii * 8 + jj] = nv;
        }
      }
      if (kb == KB - 1) sC.write(blk);
    }
  }
}

static void store_c(data_t C[I][J], hls::stream<Block> &sC) {
  float Cl[8][8][64];
#pragma HLS array_partition variable=Cl complete dim=1
#pragma HLS array_partition variable=Cl complete dim=2
#pragma HLS bind_storage variable=Cl type=ram_2p impl=lutram
  for (int t = 0; t < NT; t++) {
    int it = t / 16, jt = t % 16;
    for (int g = 0; g < 64; g++) {
#pragma HLS pipeline II=1
      Block b = sC.read();
      for (int ii = 0; ii < 8; ii++) {
#pragma HLS unroll
        for (int jj = 0; jj < 8; jj++) {
#pragma HLS unroll
          Cl[ii][jj][g] = b.v[ii * 8 + jj];
        }
      }
    }
    for (int r = 0; r < TS; r++) {
      for (int jb = 0; jb < 4; jb++) {
#pragma HLS pipeline II=2
        for (int x = 0; x < 16; x++) {
#pragma HLS unroll
          C[it * TS + r][jt * TS + jb * 16 + x] =
              Cl[r % 8][x % 8][(r / 8) * 8 + jb * 2 + x / 8];
        }
      }
    }
  }
}

extern "C" void autosa_mm(data_t A[I][K], data_t B[J][K], data_t C[I][J]) {
#pragma HLS interface m_axi port=A bundle=gmem0 offset=slave max_widen_bitwidth=512
#pragma HLS interface m_axi port=B bundle=gmem1 offset=slave max_widen_bitwidth=512
#pragma HLS interface m_axi port=C bundle=gmem2 offset=slave max_widen_bitwidth=512
#pragma HLS dataflow
  hls::stream<Word> sA("sA"), sB("sB");
  hls::stream<Block> sC("sC");
#pragma HLS stream variable=sA depth=128
#pragma HLS stream variable=sB depth=128
#pragma HLS stream variable=sC depth=4
  load_a(A, sA);
  load_b(B, sB);
  compute(sA, sB, sC);
  store_c(C, sC);
}
