/* Streaming sobel2d: 512-bit load -> line-buffer compute (32 pixels/cycle) -> 512-bit store. */
#include <stdint.h>
#include <ap_int.h>
#include <hls_stream.h>
#include "sobel2d.h"

#define LANES 32
#define WPR (WIDTH / LANES)          /* words per row = 32 */
#define NW (HEIGHT * WPR)            /* total words */
typedef ap_uint<512> word_t;

static void load(const int16_t *img, hls::stream<word_t> &s)
{
    for (int w = 0; w < NW; w++) {
#pragma HLS PIPELINE II=1
        word_t v;
        for (int k = 0; k < LANES; k++) {
#pragma HLS UNROLL
            int16_t e = img[w * LANES + k];
            v.range(16 * k + 15, 16 * k) = (uint16_t)e;
        }
        s.write(v);
    }
}

static void store(uint16_t *mag, hls::stream<word_t> &s)
{
    for (int w = 0; w < NW; w++) {
#pragma HLS PIPELINE II=1
        word_t v = s.read();
        for (int k = 0; k < LANES; k++) {
#pragma HLS UNROLL
            mag[w * LANES + k] = (uint16_t)v.range(16 * k + 15, 16 * k);
        }
    }
}

static void compute(hls::stream<word_t> &in, hls::stream<word_t> &out)
{
    word_t lb0[WPR], lb1[WPR];
#pragma HLS BIND_STORAGE variable=lb0 type=ram_2p impl=bram
#pragma HLS BIND_STORAGE variable=lb1 type=ram_2p impl=bram
    /* column triples (rows r-2, r-1, r) for word t, t-1, t-2 */
    word_t c0t, c0m, c0b;  /* t   */
    word_t c1t, c1m, c1b;  /* t-1 */
    word_t c2t, c2m, c2b;  /* t-2 */
    c0t = c0m = c0b = c1t = c1m = c1b = c2t = c2m = c2b = 0;

    for (int t = 0; t < NW + WPR + 1; t++) {
#pragma HLS PIPELINE II=1
#pragma HLS DEPENDENCE variable=lb0 inter false
#pragma HLS DEPENDENCE variable=lb1 inter false
        int w = t % WPR;
        word_t n = 0;
        if (t < NW) n = in.read();
        word_t a = lb1[w];
        word_t b = lb0[w];
        lb0[w] = a;
        lb1[w] = n;
        /* shift */
        c2t = c1t; c2m = c1m; c2b = c1b;
        c1t = c0t; c1m = c0m; c1b = c0b;
        c0t = b; c0m = a; c0b = n;

        /* now c1 is center word (t-1); c2 left, c0 right */
        int16_t T[LANES + 2], M[LANES + 2], B[LANES + 2];
#pragma HLS ARRAY_PARTITION variable=T complete
#pragma HLS ARRAY_PARTITION variable=M complete
#pragma HLS ARRAY_PARTITION variable=B complete
        T[0] = (int16_t)c2t.range(511, 496);
        M[0] = (int16_t)c2m.range(511, 496);
        B[0] = (int16_t)c2b.range(511, 496);
        T[LANES + 1] = (int16_t)c0t.range(15, 0);
        M[LANES + 1] = (int16_t)c0m.range(15, 0);
        B[LANES + 1] = (int16_t)c0b.range(15, 0);
        for (int k = 0; k < LANES; k++) {
#pragma HLS UNROLL
            T[k + 1] = (int16_t)c1t.range(16 * k + 15, 16 * k);
            M[k + 1] = (int16_t)c1m.range(16 * k + 15, 16 * k);
            B[k + 1] = (int16_t)c1b.range(16 * k + 15, 16 * k);
        }
        word_t o;
        for (int k = 0; k < LANES; k++) {
#pragma HLS UNROLL
            int16_t mx = (int16_t)((T[k + 2] - T[k]) + (M[k + 2] - M[k]) * 3 + (B[k + 2] - B[k]));
            uint16_t my = (uint16_t)((B[k] - T[k]) + (B[k + 1] - T[k + 1]) * 3 + (B[k + 2] - T[k + 2]));
            uint32_t s = (uint32_t)((int32_t)mx * mx) + (uint32_t)my * my;
            o.range(16 * k + 15, 16 * k) = (uint16_t)(65535u - s);
        }
        if (t >= WPR + 1) out.write(o);
    }
}

extern "C" {
void workload(const int16_t img[HEIGHT][WIDTH],
              uint16_t mag[HEIGHT][WIDTH])
{
#pragma HLS INTERFACE m_axi port=img offset=slave bundle=gmem0 max_widen_bitwidth=512 max_read_burst_length=64 num_read_outstanding=16
#pragma HLS INTERFACE m_axi port=mag offset=slave bundle=gmem1 max_widen_bitwidth=512 max_write_burst_length=128 num_write_outstanding=16
#pragma HLS INTERFACE s_axilite port=img bundle=control
#pragma HLS INTERFACE s_axilite port=mag bundle=control
#pragma HLS INTERFACE s_axilite port=return bundle=control
#pragma HLS DATAFLOW
    hls::stream<word_t> s_in("s_in"), s_out("s_out");
#pragma HLS STREAM variable=s_in depth=64
#pragma HLS STREAM variable=s_out depth=512
    load(&img[0][0], s_in);
    compute(s_in, s_out);
    store(&mag[0][0], s_out);
}
}
