#include <stdint.h>
#include <ap_int.h>
#include <hls_stream.h>
#include "blur.h"

#define L 32
#define WPR (WIDTH / L)
#define NIN (HEIGHT * WPR)

typedef ap_uint<512> wd_t;

static void load(const uint16_t *input, hls::stream<wd_t> &s) {
    for (int i = 0; i < NIN; i++) {
#pragma HLS PIPELINE II=1
        wd_t v;
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            v.range(16 * l + 15, 16 * l) = input[i * L + l];
        }
        s.write(v);
    }
}

static void compute(hls::stream<wd_t> &in, hls::stream<wd_t> &out) {
    static wd_t L1[WPR], L2[WPR];
#pragma HLS BIND_STORAGE variable=L1 type=ram_2p impl=lutram
#pragma HLS BIND_STORAGE variable=L2 type=ram_2p impl=lutram
    uint16_t pbx[L], pcp[L];
#pragma HLS ARRAY_PARTITION variable=pbx complete
#pragma HLS ARRAY_PARTITION variable=pcp complete
    for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
        pbx[l] = 0; pcp[l] = 0;
    }
    const int TOT = (HEIGHT + 2) * WPR + 1;
    int w = 0;
    int o = -(2 * WPR + 1);
    int y = 0, ow = 0;
    for (int i = 0; i < TOT; i++) {
#pragma HLS PIPELINE II=1
#pragma HLS DEPENDENCE variable=L1 inter false
#pragma HLS DEPENDENCE variable=L2 inter false
        wd_t cur = 0;
        if (i < NIN) cur = in.read();
        wd_t a = L1[w], b = L2[w];
        if (i < (HEIGHT + 2) * WPR) {
            L2[w] = a;
            L1[w] = cur;
        }
        uint16_t bx[L], cp[L];
#pragma HLS ARRAY_PARTITION variable=bx complete
#pragma HLS ARRAY_PARTITION variable=cp complete
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            uint32_t s = (uint32_t)cur.range(16 * l + 15, 16 * l) + (uint32_t)a.range(16 * l + 15, 16 * l) +
                         (uint32_t)b.range(16 * l + 15, 16 * l);
            bx[l] = (uint16_t)(s / 3);
            cp[l] = b.range(16 * l + 15, 16 * l);
        }
        if (o >= 0) {
            wd_t r;
            for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
                uint16_t b1 = (l + 1 < L) ? pbx[l + 1] : bx[0];
                uint16_t b2 = (l + 2 < L) ? pbx[l + 2] : bx[l + 2 - L];
                uint16_t v = (uint16_t)(((uint32_t)pbx[l] + b1 + b2) / 3);
                bool border = (y >= HEIGHT - 2) || (ow == WPR - 1 && l >= L - 2);
                r.range(16 * l + 15, 16 * l) = border ? pcp[l] : v;
            }
            out.write(r);
            if (ow == WPR - 1) { ow = 0; y++; } else ow++;
        }
        for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
            pbx[l] = bx[l];
            pcp[l] = cp[l];
        }
        o++;
        w = (w == WPR - 1) ? 0 : w + 1;
    }
}

static void store(hls::stream<wd_t> &s, uint16_t *out) {
    for (int c = 0; c < NIN / 256; c++) {
        for (int j = 0; j < 256; j++) {
#pragma HLS PIPELINE II=1
            wd_t v = s.read();
            for (int l = 0; l < L; l++) {
#pragma HLS UNROLL
                out[(c * 256 + j) * L + l] = v.range(16 * l + 15, 16 * l);
            }
        }
    }
}

extern "C" {
void workload(const uint16_t input[HEIGHT][WIDTH],
              uint16_t blur_y[HEIGHT][WIDTH])
{
#pragma HLS INTERFACE m_axi port=input offset=slave bundle=gmem0
#pragma HLS INTERFACE m_axi port=blur_y offset=slave bundle=gmem1 max_write_burst_length=256 num_write_outstanding=64 latency=0
#pragma HLS INTERFACE s_axilite port=input bundle=control
#pragma HLS INTERFACE s_axilite port=blur_y bundle=control
#pragma HLS INTERFACE s_axilite port=return bundle=control
#pragma HLS DATAFLOW
    hls::stream<wd_t> a, b;
#pragma HLS STREAM variable=a depth=512
#pragma HLS STREAM variable=b depth=512
    load(&input[0][0], a);
    compute(a, b);
    store(b, &blur_y[0][0]);
}
}
