#include "kernel.h"

// Right-looking LU; per step, row k is divided in parallel (N-1 dividers) and the
// trailing rows are updated one row per cycle with N parallel multiply-subtracts.
extern "C" void lu_kernel(data_t A[N][N], data_t L[N][N], data_t U[N][N]) {
#pragma HLS interface m_axi port=A bundle=gA max_widen_bitwidth=512
#pragma HLS interface m_axi port=L bundle=gL max_widen_bitwidth=512
#pragma HLS interface m_axi port=U bundle=gU max_widen_bitwidth=512
  data_t M[N][N];
  data_t Ub[N][N];
  data_t Lb[N][N];
#pragma HLS array_partition variable=M complete dim=2
#pragma HLS array_partition variable=Ub complete dim=2
#pragma HLS array_partition variable=Lb complete dim=2

  data_t Ain[N * N];
read:
#pragma HLS array_partition variable=Ain complete
  for (int x = 0; x < N * N / 16; x++) {
#pragma HLS pipeline II=1
    for (int t = 0; t < 16; t++) {
#pragma HLS unroll
      Ain[x * 16 + t] = ((data_t *)A)[x * 16 + t];
    }
  }
  for (int i = 0; i < N; i++) {
#pragma HLS pipeline II=1
    for (int j = 0; j < N; j++) {
#pragma HLS unroll
      M[i][j] = Ain[i * N + j];
    }
  }

step:
  for (int k = 0; k < N; k++) {
    data_t l[N];
#pragma HLS array_partition variable=l complete
    data_t p = M[k][k];
    for (int j = 0; j < N; j++) l[j] = 0;
  dv:
    for (int j = k + 1; j < N; j++) {
#pragma HLS pipeline II=1
#pragma HLS loop_tripcount min=0 max=23
      data_t q = M[k][j] / p;
      l[j] = q;
      Lb[k][j] = q;
    }
    for (int j = 0; j < N; j++) {
#pragma HLS unroll
      if (j >= k) Ub[k][j] = M[k][j];
    }
  upd:
    for (int i = k + 1; i < N; i++) {
#pragma HLS pipeline II=1
#pragma HLS loop_tripcount min=0 max=23
      data_t mik = M[i][k];
      for (int j = 0; j < N; j++) {
#pragma HLS unroll
        if (j > k) M[i][j] = M[i][j] - mik * l[j];
      }
    }
  }

  data_t Uo[N * N], Lo[N * N];
#pragma HLS array_partition variable=Uo complete
#pragma HLS array_partition variable=Lo complete
  for (int i = 0; i < N; i++) {
#pragma HLS pipeline II=1
    for (int j = 0; j < N; j++) {
#pragma HLS unroll
      Uo[i * N + j] = Ub[i][j];
      Lo[i * N + j] = Lb[i][j];
    }
  }
wr:
  for (int x = 0; x < N * N / 16; x++) {
#pragma HLS pipeline II=1
    for (int t = 0; t < 16; t++) {
#pragma HLS unroll
      ((data_t *)U)[x * 16 + t] = Uo[x * 16 + t];
      ((data_t *)L)[x * 16 + t] = Lo[x * 16 + t];
    }
  }
}
