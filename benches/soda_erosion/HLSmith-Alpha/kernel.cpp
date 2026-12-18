#include <stdint.h>
#include <ap_int.h>
#include <hls_stream.h>
#include "erosion.h"

#define L 32                       /* int16 lanes per 512-bit word */
#define WPR (WIDTH / L)            /* words per row */
#define NW (WPR * HEIGHT)          /* total words */
#define DLY (9 * WPR + 1)          /* input word lead over output word */
#define NOUT (NW + 1 - DLY)        /* output words written */

typedef ap_uint<512> word_t;

#define mn(a, b) (((a) < (b)) ? (a) : (b))

static void load(const int16_t *in, hls::stream<word_t> &s)
{
    for (int k = 0; k < NW; k++) {
#pragma HLS PIPELINE II=1
        word_t w;
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            w.range(16 * l + 15, 16 * l) = in[k * L + l];
        }
        s.write(w);
    }
}

static void store(hls::stream<word_t> &s, int16_t *out)
{
    for (int j = 0; j < NOUT; j++) {
#pragma HLS PIPELINE II=1
        word_t w = s.read();
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            out[j * L + l] = (int16_t)w.range(16 * l + 15, 16 * l);
        }
    }
}

static void compute(hls::stream<word_t> &si, hls::stream<word_t> &so)
{
    static word_t lb[18][WPR];
#pragma HLS ARRAY_PARTITION variable=lb complete dim=1
#pragma HLS BIND_STORAGE variable=lb type=ram_2p impl=lutram

    word_t t0 = 0, t1 = 0;   /* tmp words j-1, j */
    int c = 0;

    for (int k = 0; k < NW + 1; k++) {
#pragma HLS PIPELINE II=1
#pragma HLS DEPENDENCE variable=lb inter false
        int16_t col[19][L];
#pragma HLS ARRAY_PARTITION variable=col complete dim=0
        word_t win = 0;
        if (k < NW) win = si.read();
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            col[0][l] = (int16_t)win.range(16 * l + 15, 16 * l);
        }
        for (int r = 0; r < 18; r++) {
#pragma HLS UNROLL
            word_t w = lb[r][c];
            for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
                col[r + 1][l] = (int16_t)w.range(16 * l + 15, 16 * l);
            }
        }
        for (int r = 17; r >= 1; r--) {
#pragma HLS UNROLL
            lb[r][c] = lb[r - 1][c];
        }
        lb[0][c] = win;

        int16_t T[L];
#pragma HLS ARRAY_PARTITION variable=T complete
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            int16_t m = col[0][l];
            for (int r = 1; r < 19; r++) m = mn(m, col[r][l]);
            T[l] = m;
        }
        int16_t a[3 * L];
#pragma HLS ARRAY_PARTITION variable=a complete
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            a[l] = (int16_t)t0.range(16 * l + 15, 16 * l);
            a[L + l] = (int16_t)t1.range(16 * l + 15, 16 * l);
            a[2 * L + l] = T[l];
        }
        word_t nw;
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            nw.range(16 * l + 15, 16 * l) = T[l];
        }
        if (k >= DLY) {
            word_t ow;
            for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
                int16_t m = a[L + l - 9];
                for (int d = -8; d <= 9; d++) m = mn(m, a[L + l + d]);
                ow.range(16 * l + 15, 16 * l) = m;
            }
            so.write(ow);
        }
        t0 = t1;
        t1 = nw;
        c = (c == WPR - 1) ? 0 : c + 1;
    }
}

extern "C" {
void workload(const int16_t input[HEIGHT][WIDTH],
              int16_t output[HEIGHT][WIDTH])
{
#pragma HLS INTERFACE m_axi port=input offset=slave bundle=gmem0 max_widen_bitwidth=512 max_read_burst_length=64 num_read_outstanding=16
#pragma HLS INTERFACE m_axi port=output offset=slave bundle=gmem1 max_widen_bitwidth=512 max_write_burst_length=64 num_write_outstanding=16
#pragma HLS INTERFACE s_axilite port=input bundle=control
#pragma HLS INTERFACE s_axilite port=output bundle=control
#pragma HLS INTERFACE s_axilite port=return bundle=control
#pragma HLS DATAFLOW
    hls::stream<word_t> s1("s1"), s2("s2");
#pragma HLS STREAM variable=s1 depth=8
#pragma HLS STREAM variable=s2 depth=8
    load(&input[0][0], s1);
    compute(s1, s2);
    store(s2, &output[0][0]);
}
}
