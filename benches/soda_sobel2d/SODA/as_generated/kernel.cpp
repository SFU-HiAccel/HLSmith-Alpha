// this file can be generated from the following SODA DSL
/*
kernel: sobel2d
burst width: 512
iterate: 1
unroll factor: 32
input dram 0 int16: img(32, *)
local int16: mag_x(0, 0) = (img(1, -1) - img(-1, -1)) + ((img(1, 0) - img(-1, 0)) * 3) + (img(1, 1) - img(-1, 1))
local uint16: mag_y(0, 0) = uint16((img(-1, 1) - img(-1, -1)) + ((img(0, 1) - img(0, -1)) * 3) + (img(1, 1) - img(1, -1)))
output dram 1 uint16: mag(0, 0) = uint16(65535 - ((mag_x(0, 0) * mag_x(0, 0)) + (mag_y(0, 0) * mag_y(0, 0))))
border: ignore
cluster: none
*/

// stencil window size: (3, 3)
// stencil distace: 2050
// data layout is documented at
// https://github.com/Blaok/soda/blob/master/docs/data-layout.md

#include <cfloat>
#include <cmath>
#include <cstdbool>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include <algorithm>
#include <tuple>

#include <ap_int.h>
#include <hls_stream.h>

#ifdef __SYNTHESIS__
#warning this file should be used for simulation only
#warning synthesis result may be sub-optimal
#endif  // __SYNTHESIS__

template<typename To, typename From>
To Reinterpret(From val) {
#pragma HLS inline
  return reinterpret_cast<To&>(val);
}

template<typename T>
struct Data {
  T data;
  bool ctrl;
};

template<typename T>
bool ReadData(T& data, hls::stream<Data<T>>& from) {
#pragma HLS inline
  const auto tmp = from.read();
  data = tmp.data;
  return tmp.ctrl;
}

template<typename T>
void WriteData(hls::stream<Data<T>>& to, const T& data, bool ctrl) {
#pragma HLS inline
  Data<T> tmp;
  tmp.data = data;
  tmp.ctrl = ctrl;
  to.write(tmp);
}

template <typename T>
void BurstRead(hls::stream<Data<T>>& to, T* from, uint64_t data_num) {
load:
  for (uint64_t i = 0; i < data_num;) {
#pragma HLS pipeline II = 1
    const uint64_t next_i = i + 1;
    WriteData(to, from[i], next_i < data_num);
    i = next_i;
  }
}

template <typename T>
void BurstWrite(T* to, hls::stream<Data<T>>& from, uint64_t data_num) {
store:
  for (uint64_t i = 0; i < data_num; ++i) {
#pragma HLS pipeline II = 1
    T buf;
    ReadData(buf, from);
    to[i] = buf;
  }
}

void Module0Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_3, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_4, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_5, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_6, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_7, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_8, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_9, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_10, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_11, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_12, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_13, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_14, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_15, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_16, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_17, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_18, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_19, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_20, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_21, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_22, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_23, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_24, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_25, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_26, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_27, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_28, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_29, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_30, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_31, 
  /* input*/ hls::stream<Data<ap_uint<512>>>& dram_img_bank_0_fifo)
{
#pragma HLS aggregate bit variable = dram_img_bank_0_fifo
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_st_3
#pragma HLS aggregate bit variable = fifo_st_4
#pragma HLS aggregate bit variable = fifo_st_5
#pragma HLS aggregate bit variable = fifo_st_6
#pragma HLS aggregate bit variable = fifo_st_7
#pragma HLS aggregate bit variable = fifo_st_8
#pragma HLS aggregate bit variable = fifo_st_9
#pragma HLS aggregate bit variable = fifo_st_10
#pragma HLS aggregate bit variable = fifo_st_11
#pragma HLS aggregate bit variable = fifo_st_12
#pragma HLS aggregate bit variable = fifo_st_13
#pragma HLS aggregate bit variable = fifo_st_14
#pragma HLS aggregate bit variable = fifo_st_15
#pragma HLS aggregate bit variable = fifo_st_16
#pragma HLS aggregate bit variable = fifo_st_17
#pragma HLS aggregate bit variable = fifo_st_18
#pragma HLS aggregate bit variable = fifo_st_19
#pragma HLS aggregate bit variable = fifo_st_20
#pragma HLS aggregate bit variable = fifo_st_21
#pragma HLS aggregate bit variable = fifo_st_22
#pragma HLS aggregate bit variable = fifo_st_23
#pragma HLS aggregate bit variable = fifo_st_24
#pragma HLS aggregate bit variable = fifo_st_25
#pragma HLS aggregate bit variable = fifo_st_26
#pragma HLS aggregate bit variable = fifo_st_27
#pragma HLS aggregate bit variable = fifo_st_28
#pragma HLS aggregate bit variable = fifo_st_29
#pragma HLS aggregate bit variable = fifo_st_30
#pragma HLS aggregate bit variable = fifo_st_31
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_0:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!dram_img_bank_0_fifo.empty())
    {
      ap_uint<512> dram_img_bank_0_buf;
      const bool dram_img_bank_0_buf_enable = ReadData(dram_img_bank_0_buf, dram_img_bank_0_fifo);
      const bool enabled = dram_img_bank_0_buf_enable;
      enable = enabled;
      WriteData(fifo_st_0, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(479, 464))), enabled);
      WriteData(fifo_st_1, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(511, 496))), enabled);
      WriteData(fifo_st_2, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(463, 448))), enabled);
      WriteData(fifo_st_3, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(495, 480))), enabled);
      WriteData(fifo_st_4, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(447, 432))), enabled);
      WriteData(fifo_st_5, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(431, 416))), enabled);
      WriteData(fifo_st_6, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(415, 400))), enabled);
      WriteData(fifo_st_7, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(399, 384))), enabled);
      WriteData(fifo_st_8, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(383, 368))), enabled);
      WriteData(fifo_st_9, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(367, 352))), enabled);
      WriteData(fifo_st_10, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(351, 336))), enabled);
      WriteData(fifo_st_11, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(335, 320))), enabled);
      WriteData(fifo_st_12, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(319, 304))), enabled);
      WriteData(fifo_st_13, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(303, 288))), enabled);
      WriteData(fifo_st_14, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(287, 272))), enabled);
      WriteData(fifo_st_15, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(271, 256))), enabled);
      WriteData(fifo_st_16, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(255, 240))), enabled);
      WriteData(fifo_st_17, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(239, 224))), enabled);
      WriteData(fifo_st_18, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(223, 208))), enabled);
      WriteData(fifo_st_19, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(207, 192))), enabled);
      WriteData(fifo_st_20, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(191, 176))), enabled);
      WriteData(fifo_st_21, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(175, 160))), enabled);
      WriteData(fifo_st_22, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(159, 144))), enabled);
      WriteData(fifo_st_23, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(143, 128))), enabled);
      WriteData(fifo_st_24, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(127, 112))), enabled);
      WriteData(fifo_st_25, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(111, 96))), enabled);
      WriteData(fifo_st_26, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(95, 80))), enabled);
      WriteData(fifo_st_27, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(79, 64))), enabled);
      WriteData(fifo_st_28, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(63, 48))), enabled);
      WriteData(fifo_st_29, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(47, 32))), enabled);
      WriteData(fifo_st_30, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(31, 16))), enabled);
      WriteData(fifo_st_31, Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(15, 0))), enabled);
    } // if not empty
  } // for module_0
} // Module0Func

void Module1Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_3, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_4, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_5, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_st_3
#pragma HLS aggregate bit variable = fifo_st_4
#pragma HLS aggregate bit variable = fifo_st_5
#pragma HLS aggregate bit variable = fifo_ld_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_1:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      WriteData(fifo_st_0, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_1, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_2, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_3, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_4, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_5, int16_t(fifo_ref_0), enabled);
    } // if not empty
  } // for module_1
} // Module1Func

void Module2Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_ld_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_2:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      WriteData(fifo_st_0, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_1, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_2, int16_t(fifo_ref_0), enabled);
    } // if not empty
  } // for module_2
} // Module2Func

void Module3Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_3, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_st_3
#pragma HLS aggregate bit variable = fifo_ld_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_3:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      WriteData(fifo_st_0, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_1, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_2, int16_t(fifo_ref_0), enabled);
      WriteData(fifo_st_3, int16_t(fifo_ref_0), enabled);
    } // if not empty
  } // for module_3
} // Module3Func

void Module4Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<5> ptr_delay_32 = 0;
  int16_t fifo_ref_0_delayed_32_buf[32];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_32_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_4:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_32_buf distance = 32
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_32 = fifo_ref_0_delayed_32_buf[ptr_delay_32];;
      const int16_t let_0 = fifo_ref_0_delayed_32;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      WriteData(fifo_st_2, int16_t(let_0), enabled);
      fifo_ref_0_delayed_32_buf[ptr_delay_32] = fifo_ref_0;
      ptr_delay_32 < 31 ? (++ptr_delay_32) : (ptr_delay_32 = 0);
    } // if not empty
  } // for module_4
} // Module4Func

void Module5Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_3, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_st_3
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<1> ptr_delay_1 = 0;
  int16_t fifo_ref_0_delayed_1_buf[1];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_1_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_5:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_1_buf distance = 1
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_1 = fifo_ref_0_delayed_1_buf[ptr_delay_1];;
      const int16_t let_0 = fifo_ref_0_delayed_1;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      WriteData(fifo_st_2, int16_t(let_0), enabled);
      WriteData(fifo_st_3, int16_t(let_0), enabled);
      fifo_ref_0_delayed_1_buf[ptr_delay_1] = fifo_ref_0;
      ptr_delay_1 < 0 ? (++ptr_delay_1) : (ptr_delay_1 = 0);
    } // if not empty
  } // for module_5
} // Module5Func

void Module6Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<1> ptr_delay_1 = 0;
  int16_t fifo_ref_0_delayed_1_buf[1];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_1_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_6:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_1_buf distance = 1
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_1 = fifo_ref_0_delayed_1_buf[ptr_delay_1];;
      const int16_t let_0 = fifo_ref_0_delayed_1;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      WriteData(fifo_st_2, int16_t(let_0), enabled);
      fifo_ref_0_delayed_1_buf[ptr_delay_1] = fifo_ref_0;
      ptr_delay_1 < 0 ? (++ptr_delay_1) : (ptr_delay_1 = 0);
    } // if not empty
  } // for module_6
} // Module6Func

void Module7Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_3, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_4, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_st_3
#pragma HLS aggregate bit variable = fifo_st_4
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<5> ptr_delay_32 = 0;
  int16_t fifo_ref_0_delayed_32_buf[32];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_32_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_7:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_32_buf distance = 32
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_32 = fifo_ref_0_delayed_32_buf[ptr_delay_32];;
      const int16_t let_0 = fifo_ref_0_delayed_32;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      WriteData(fifo_st_2, int16_t(let_0), enabled);
      WriteData(fifo_st_3, int16_t(let_0), enabled);
      WriteData(fifo_st_4, int16_t(let_0), enabled);
      fifo_ref_0_delayed_32_buf[ptr_delay_32] = fifo_ref_0;
      ptr_delay_32 < 31 ? (++ptr_delay_32) : (ptr_delay_32 = 0);
    } // if not empty
  } // for module_7
} // Module7Func

void Module8Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<5> ptr_delay_31 = 0;
  int16_t fifo_ref_0_delayed_31_buf[31];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_31_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_8:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_31_buf distance = 31
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_31 = fifo_ref_0_delayed_31_buf[ptr_delay_31];;
      const int16_t let_0 = fifo_ref_0_delayed_31;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      fifo_ref_0_delayed_31_buf[ptr_delay_31] = fifo_ref_0;
      ptr_delay_31 < 30 ? (++ptr_delay_31) : (ptr_delay_31 = 0);
    } // if not empty
  } // for module_8
} // Module8Func

void Module9Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_1, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_2, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_3, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_4, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_5)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
#pragma HLS aggregate bit variable = fifo_ld_1
#pragma HLS aggregate bit variable = fifo_ld_2
#pragma HLS aggregate bit variable = fifo_ld_3
#pragma HLS aggregate bit variable = fifo_ld_4
#pragma HLS aggregate bit variable = fifo_ld_5
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_9:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty() && !fifo_ld_1.empty() && !fifo_ld_2.empty() && !fifo_ld_3.empty() && !fifo_ld_4.empty() && !fifo_ld_5.empty())
    {
      int16_t fifo_ref_0;
      int16_t fifo_ref_1;
      int16_t fifo_ref_2;
      int16_t fifo_ref_3;
      int16_t fifo_ref_4;
      int16_t fifo_ref_5;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool fifo_ref_1_enable = ReadData(fifo_ref_1, fifo_ld_1);
      const bool fifo_ref_2_enable = ReadData(fifo_ref_2, fifo_ld_2);
      const bool fifo_ref_3_enable = ReadData(fifo_ref_3, fifo_ld_3);
      const bool fifo_ref_4_enable = ReadData(fifo_ref_4, fifo_ld_4);
      const bool fifo_ref_5_enable = ReadData(fifo_ref_5, fifo_ld_5);
      const bool enabled = fifo_ref_0_enable && fifo_ref_1_enable && fifo_ref_2_enable && fifo_ref_3_enable && fifo_ref_4_enable && fifo_ref_5_enable;
      enable = enabled;
      WriteData(fifo_st_0, int16_t((int16_t)((fifo_ref_0 - fifo_ref_1) + ((fifo_ref_2 - fifo_ref_3) * 3) + (fifo_ref_4 - fifo_ref_5))), enabled);
    } // if not empty
  } // for module_9
} // Module9Func

void Module10Func(
  /*output*/ hls::stream<Data<uint16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_1, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_2, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_3, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_4, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_5)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
#pragma HLS aggregate bit variable = fifo_ld_1
#pragma HLS aggregate bit variable = fifo_ld_2
#pragma HLS aggregate bit variable = fifo_ld_3
#pragma HLS aggregate bit variable = fifo_ld_4
#pragma HLS aggregate bit variable = fifo_ld_5
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_10:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty() && !fifo_ld_1.empty() && !fifo_ld_2.empty() && !fifo_ld_3.empty() && !fifo_ld_4.empty() && !fifo_ld_5.empty())
    {
      int16_t fifo_ref_0;
      int16_t fifo_ref_1;
      int16_t fifo_ref_2;
      int16_t fifo_ref_3;
      int16_t fifo_ref_4;
      int16_t fifo_ref_5;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool fifo_ref_1_enable = ReadData(fifo_ref_1, fifo_ld_1);
      const bool fifo_ref_2_enable = ReadData(fifo_ref_2, fifo_ld_2);
      const bool fifo_ref_3_enable = ReadData(fifo_ref_3, fifo_ld_3);
      const bool fifo_ref_4_enable = ReadData(fifo_ref_4, fifo_ld_4);
      const bool fifo_ref_5_enable = ReadData(fifo_ref_5, fifo_ld_5);
      const bool enabled = fifo_ref_0_enable && fifo_ref_1_enable && fifo_ref_2_enable && fifo_ref_3_enable && fifo_ref_4_enable && fifo_ref_5_enable;
      enable = enabled;
      WriteData(fifo_st_0, uint16_t((uint16_t)((fifo_ref_0 - fifo_ref_1) + ((fifo_ref_2 - fifo_ref_3) * 3) + (fifo_ref_4 - fifo_ref_5))), enabled);
    } // if not empty
  } // for module_10
} // Module10Func

void Module11Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_11:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      WriteData(fifo_st_0, int16_t(fifo_ref_0), enabled);
    } // if not empty
  } // for module_11
} // Module11Func

void Module12Func(
  /*output*/ hls::stream<Data<uint16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_12:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty())
    {
      uint16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      WriteData(fifo_st_0, uint16_t(fifo_ref_0), enabled);
    } // if not empty
  } // for module_12
} // Module12Func

void Module13Func(
  /*output*/ hls::stream<Data<uint16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_1)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
#pragma HLS aggregate bit variable = fifo_ld_1
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_13:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty() && !fifo_ld_1.empty())
    {
      int16_t fifo_ref_0;
      uint16_t fifo_ref_1;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool fifo_ref_1_enable = ReadData(fifo_ref_1, fifo_ld_1);
      const bool enabled = fifo_ref_0_enable && fifo_ref_1_enable;
      enable = enabled;
      WriteData(fifo_st_0, uint16_t((uint16_t)(65535 - ((fifo_ref_0 * fifo_ref_0) + (fifo_ref_1 * fifo_ref_1)))), enabled);
    } // if not empty
  } // for module_13
} // Module13Func

void Module14Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<1> ptr_delay_1 = 0;
  int16_t fifo_ref_0_delayed_1_buf[1];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_1_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_14:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_1_buf distance = 1
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_1 = fifo_ref_0_delayed_1_buf[ptr_delay_1];;
      const int16_t let_0 = fifo_ref_0_delayed_1;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      fifo_ref_0_delayed_1_buf[ptr_delay_1] = fifo_ref_0;
      ptr_delay_1 < 0 ? (++ptr_delay_1) : (ptr_delay_1 = 0);
    } // if not empty
  } // for module_14
} // Module14Func

void Module15Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<5> ptr_delay_31 = 0;
  int16_t fifo_ref_0_delayed_31_buf[31];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_31_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_15:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_31_buf distance = 31
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_31 = fifo_ref_0_delayed_31_buf[ptr_delay_31];;
      const int16_t let_0 = fifo_ref_0_delayed_31;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      WriteData(fifo_st_2, int16_t(let_0), enabled);
      fifo_ref_0_delayed_31_buf[ptr_delay_31] = fifo_ref_0;
      ptr_delay_31 < 30 ? (++ptr_delay_31) : (ptr_delay_31 = 0);
    } // if not empty
  } // for module_15
} // Module15Func

void Module16Func(
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_0, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_1, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_2, 
  /*output*/ hls::stream<Data<int16_t>>& fifo_st_3, 
  /* input*/ hls::stream<Data<int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_st_1
#pragma HLS aggregate bit variable = fifo_st_2
#pragma HLS aggregate bit variable = fifo_st_3
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<5> ptr_delay_31 = 0;
  int16_t fifo_ref_0_delayed_31_buf[31];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = fifo_ref_0_delayed_31_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_16:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = fifo_ref_0_delayed_31_buf distance = 31
    if (!fifo_ld_0.empty())
    {
      int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t fifo_ref_0_delayed_31 = fifo_ref_0_delayed_31_buf[ptr_delay_31];;
      const int16_t let_0 = fifo_ref_0_delayed_31;
      WriteData(fifo_st_0, int16_t(let_0), enabled);
      WriteData(fifo_st_1, int16_t(let_0), enabled);
      WriteData(fifo_st_2, int16_t(let_0), enabled);
      WriteData(fifo_st_3, int16_t(let_0), enabled);
      fifo_ref_0_delayed_31_buf[ptr_delay_31] = fifo_ref_0;
      ptr_delay_31 < 30 ? (++ptr_delay_31) : (ptr_delay_31 = 0);
    } // if not empty
  } // for module_16
} // Module16Func

void Module17Func(
  /*output*/ hls::stream<Data<ap_uint<512>>>& dram_mag_bank_1_fifo, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_0, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_1, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_2, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_3, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_4, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_5, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_6, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_7, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_8, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_9, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_10, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_11, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_12, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_13, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_14, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_15, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_16, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_17, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_18, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_19, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_20, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_21, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_22, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_23, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_24, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_25, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_26, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_27, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_28, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_29, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_30, 
  /* input*/ hls::stream<Data<uint16_t>>& fifo_ld_31)
{
#pragma HLS aggregate bit variable = dram_mag_bank_1_fifo
#pragma HLS aggregate bit variable = fifo_ld_0
#pragma HLS aggregate bit variable = fifo_ld_1
#pragma HLS aggregate bit variable = fifo_ld_2
#pragma HLS aggregate bit variable = fifo_ld_3
#pragma HLS aggregate bit variable = fifo_ld_4
#pragma HLS aggregate bit variable = fifo_ld_5
#pragma HLS aggregate bit variable = fifo_ld_6
#pragma HLS aggregate bit variable = fifo_ld_7
#pragma HLS aggregate bit variable = fifo_ld_8
#pragma HLS aggregate bit variable = fifo_ld_9
#pragma HLS aggregate bit variable = fifo_ld_10
#pragma HLS aggregate bit variable = fifo_ld_11
#pragma HLS aggregate bit variable = fifo_ld_12
#pragma HLS aggregate bit variable = fifo_ld_13
#pragma HLS aggregate bit variable = fifo_ld_14
#pragma HLS aggregate bit variable = fifo_ld_15
#pragma HLS aggregate bit variable = fifo_ld_16
#pragma HLS aggregate bit variable = fifo_ld_17
#pragma HLS aggregate bit variable = fifo_ld_18
#pragma HLS aggregate bit variable = fifo_ld_19
#pragma HLS aggregate bit variable = fifo_ld_20
#pragma HLS aggregate bit variable = fifo_ld_21
#pragma HLS aggregate bit variable = fifo_ld_22
#pragma HLS aggregate bit variable = fifo_ld_23
#pragma HLS aggregate bit variable = fifo_ld_24
#pragma HLS aggregate bit variable = fifo_ld_25
#pragma HLS aggregate bit variable = fifo_ld_26
#pragma HLS aggregate bit variable = fifo_ld_27
#pragma HLS aggregate bit variable = fifo_ld_28
#pragma HLS aggregate bit variable = fifo_ld_29
#pragma HLS aggregate bit variable = fifo_ld_30
#pragma HLS aggregate bit variable = fifo_ld_31
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_17:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty() && !fifo_ld_1.empty() && !fifo_ld_2.empty() && !fifo_ld_3.empty() && !fifo_ld_4.empty() && !fifo_ld_5.empty() && !fifo_ld_6.empty() && !fifo_ld_7.empty() && !fifo_ld_8.empty() && !fifo_ld_9.empty() && !fifo_ld_10.empty() && !fifo_ld_11.empty() && !fifo_ld_12.empty() && !fifo_ld_13.empty() && !fifo_ld_14.empty() && !fifo_ld_15.empty() && !fifo_ld_16.empty() && !fifo_ld_17.empty() && !fifo_ld_18.empty() && !fifo_ld_19.empty() && !fifo_ld_20.empty() && !fifo_ld_21.empty() && !fifo_ld_22.empty() && !fifo_ld_23.empty() && !fifo_ld_24.empty() && !fifo_ld_25.empty() && !fifo_ld_26.empty() && !fifo_ld_27.empty() && !fifo_ld_28.empty() && !fifo_ld_29.empty() && !fifo_ld_30.empty() && !fifo_ld_31.empty())
    {
      uint16_t fifo_ref_0;
      uint16_t fifo_ref_1;
      uint16_t fifo_ref_2;
      uint16_t fifo_ref_3;
      uint16_t fifo_ref_4;
      uint16_t fifo_ref_5;
      uint16_t fifo_ref_6;
      uint16_t fifo_ref_7;
      uint16_t fifo_ref_8;
      uint16_t fifo_ref_9;
      uint16_t fifo_ref_10;
      uint16_t fifo_ref_11;
      uint16_t fifo_ref_12;
      uint16_t fifo_ref_13;
      uint16_t fifo_ref_14;
      uint16_t fifo_ref_15;
      uint16_t fifo_ref_16;
      uint16_t fifo_ref_17;
      uint16_t fifo_ref_18;
      uint16_t fifo_ref_19;
      uint16_t fifo_ref_20;
      uint16_t fifo_ref_21;
      uint16_t fifo_ref_22;
      uint16_t fifo_ref_23;
      uint16_t fifo_ref_24;
      uint16_t fifo_ref_25;
      uint16_t fifo_ref_26;
      uint16_t fifo_ref_27;
      uint16_t fifo_ref_28;
      uint16_t fifo_ref_29;
      uint16_t fifo_ref_30;
      uint16_t fifo_ref_31;
      ap_uint<512> dram_mag_bank_1_buf;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool fifo_ref_1_enable = ReadData(fifo_ref_1, fifo_ld_1);
      const bool fifo_ref_2_enable = ReadData(fifo_ref_2, fifo_ld_2);
      const bool fifo_ref_3_enable = ReadData(fifo_ref_3, fifo_ld_3);
      const bool fifo_ref_4_enable = ReadData(fifo_ref_4, fifo_ld_4);
      const bool fifo_ref_5_enable = ReadData(fifo_ref_5, fifo_ld_5);
      const bool fifo_ref_6_enable = ReadData(fifo_ref_6, fifo_ld_6);
      const bool fifo_ref_7_enable = ReadData(fifo_ref_7, fifo_ld_7);
      const bool fifo_ref_8_enable = ReadData(fifo_ref_8, fifo_ld_8);
      const bool fifo_ref_9_enable = ReadData(fifo_ref_9, fifo_ld_9);
      const bool fifo_ref_10_enable = ReadData(fifo_ref_10, fifo_ld_10);
      const bool fifo_ref_11_enable = ReadData(fifo_ref_11, fifo_ld_11);
      const bool fifo_ref_12_enable = ReadData(fifo_ref_12, fifo_ld_12);
      const bool fifo_ref_13_enable = ReadData(fifo_ref_13, fifo_ld_13);
      const bool fifo_ref_14_enable = ReadData(fifo_ref_14, fifo_ld_14);
      const bool fifo_ref_15_enable = ReadData(fifo_ref_15, fifo_ld_15);
      const bool fifo_ref_16_enable = ReadData(fifo_ref_16, fifo_ld_16);
      const bool fifo_ref_17_enable = ReadData(fifo_ref_17, fifo_ld_17);
      const bool fifo_ref_18_enable = ReadData(fifo_ref_18, fifo_ld_18);
      const bool fifo_ref_19_enable = ReadData(fifo_ref_19, fifo_ld_19);
      const bool fifo_ref_20_enable = ReadData(fifo_ref_20, fifo_ld_20);
      const bool fifo_ref_21_enable = ReadData(fifo_ref_21, fifo_ld_21);
      const bool fifo_ref_22_enable = ReadData(fifo_ref_22, fifo_ld_22);
      const bool fifo_ref_23_enable = ReadData(fifo_ref_23, fifo_ld_23);
      const bool fifo_ref_24_enable = ReadData(fifo_ref_24, fifo_ld_24);
      const bool fifo_ref_25_enable = ReadData(fifo_ref_25, fifo_ld_25);
      const bool fifo_ref_26_enable = ReadData(fifo_ref_26, fifo_ld_26);
      const bool fifo_ref_27_enable = ReadData(fifo_ref_27, fifo_ld_27);
      const bool fifo_ref_28_enable = ReadData(fifo_ref_28, fifo_ld_28);
      const bool fifo_ref_29_enable = ReadData(fifo_ref_29, fifo_ld_29);
      const bool fifo_ref_30_enable = ReadData(fifo_ref_30, fifo_ld_30);
      const bool fifo_ref_31_enable = ReadData(fifo_ref_31, fifo_ld_31);
      const bool enabled = fifo_ref_0_enable && fifo_ref_1_enable && fifo_ref_2_enable && fifo_ref_3_enable && fifo_ref_4_enable && fifo_ref_5_enable && fifo_ref_6_enable && fifo_ref_7_enable && fifo_ref_8_enable && fifo_ref_9_enable && fifo_ref_10_enable && fifo_ref_11_enable && fifo_ref_12_enable && fifo_ref_13_enable && fifo_ref_14_enable && fifo_ref_15_enable && fifo_ref_16_enable && fifo_ref_17_enable && fifo_ref_18_enable && fifo_ref_19_enable && fifo_ref_20_enable && fifo_ref_21_enable && fifo_ref_22_enable && fifo_ref_23_enable && fifo_ref_24_enable && fifo_ref_25_enable && fifo_ref_26_enable && fifo_ref_27_enable && fifo_ref_28_enable && fifo_ref_29_enable && fifo_ref_30_enable && fifo_ref_31_enable;
      enable = enabled;
      dram_mag_bank_1_buf(479, 464) = Reinterpret<ap_uint<16>>(fifo_ref_0);
      dram_mag_bank_1_buf(463, 448) = Reinterpret<ap_uint<16>>(fifo_ref_1);
      dram_mag_bank_1_buf(447, 432) = Reinterpret<ap_uint<16>>(fifo_ref_2);
      dram_mag_bank_1_buf(431, 416) = Reinterpret<ap_uint<16>>(fifo_ref_3);
      dram_mag_bank_1_buf(415, 400) = Reinterpret<ap_uint<16>>(fifo_ref_4);
      dram_mag_bank_1_buf(399, 384) = Reinterpret<ap_uint<16>>(fifo_ref_5);
      dram_mag_bank_1_buf(383, 368) = Reinterpret<ap_uint<16>>(fifo_ref_6);
      dram_mag_bank_1_buf(367, 352) = Reinterpret<ap_uint<16>>(fifo_ref_7);
      dram_mag_bank_1_buf(351, 336) = Reinterpret<ap_uint<16>>(fifo_ref_8);
      dram_mag_bank_1_buf(335, 320) = Reinterpret<ap_uint<16>>(fifo_ref_9);
      dram_mag_bank_1_buf(319, 304) = Reinterpret<ap_uint<16>>(fifo_ref_10);
      dram_mag_bank_1_buf(303, 288) = Reinterpret<ap_uint<16>>(fifo_ref_11);
      dram_mag_bank_1_buf(287, 272) = Reinterpret<ap_uint<16>>(fifo_ref_12);
      dram_mag_bank_1_buf(271, 256) = Reinterpret<ap_uint<16>>(fifo_ref_13);
      dram_mag_bank_1_buf(255, 240) = Reinterpret<ap_uint<16>>(fifo_ref_14);
      dram_mag_bank_1_buf(239, 224) = Reinterpret<ap_uint<16>>(fifo_ref_15);
      dram_mag_bank_1_buf(223, 208) = Reinterpret<ap_uint<16>>(fifo_ref_16);
      dram_mag_bank_1_buf(207, 192) = Reinterpret<ap_uint<16>>(fifo_ref_17);
      dram_mag_bank_1_buf(191, 176) = Reinterpret<ap_uint<16>>(fifo_ref_18);
      dram_mag_bank_1_buf(175, 160) = Reinterpret<ap_uint<16>>(fifo_ref_19);
      dram_mag_bank_1_buf(159, 144) = Reinterpret<ap_uint<16>>(fifo_ref_20);
      dram_mag_bank_1_buf(143, 128) = Reinterpret<ap_uint<16>>(fifo_ref_21);
      dram_mag_bank_1_buf(127, 112) = Reinterpret<ap_uint<16>>(fifo_ref_22);
      dram_mag_bank_1_buf(111, 96) = Reinterpret<ap_uint<16>>(fifo_ref_23);
      dram_mag_bank_1_buf(95, 80) = Reinterpret<ap_uint<16>>(fifo_ref_24);
      dram_mag_bank_1_buf(79, 64) = Reinterpret<ap_uint<16>>(fifo_ref_25);
      dram_mag_bank_1_buf(63, 48) = Reinterpret<ap_uint<16>>(fifo_ref_26);
      dram_mag_bank_1_buf(47, 32) = Reinterpret<ap_uint<16>>(fifo_ref_27);
      dram_mag_bank_1_buf(511, 496) = Reinterpret<ap_uint<16>>(fifo_ref_28);
      dram_mag_bank_1_buf(495, 480) = Reinterpret<ap_uint<16>>(fifo_ref_29);
      dram_mag_bank_1_buf(31, 16) = Reinterpret<ap_uint<16>>(fifo_ref_30);
      dram_mag_bank_1_buf(15, 0) = Reinterpret<ap_uint<16>>(fifo_ref_31);
      WriteData(dram_mag_bank_1_fifo, dram_mag_bank_1_buf, enabled);
    } // if not empty
  } // for module_17
} // Module17Func

extern "C" {

void sobel2d_kernel(
  ap_uint<512>* bank_1_mag, 
  ap_uint<512>* bank_0_img, 
  uint64_t coalesced_data_num)
{
#pragma HLS interface m_axi port = bank_1_mag offset = slave bundle = mag_bank_1 depth = 32834
#pragma HLS interface m_axi port = bank_0_img offset = slave bundle = img_bank_0 depth = 32834
#pragma HLS interface s_axilite port = bank_1_mag bundle = control
#pragma HLS interface s_axilite port = bank_0_img bundle = control
#pragma HLS interface s_axilite port = coalesced_data_num bundle = control
#pragma HLS interface s_axilite port = return bundle = control

  hls::stream<Data<ap_uint<512>>> bank_0_img_buf("bank_0_img_buf");
#pragma HLS stream variable = bank_0_img_buf depth = 32
#pragma HLS aggregate bit variable = bank_0_img_buf
  hls::stream<Data<ap_uint<512>>> bank_1_mag_buf("bank_1_mag_buf");
#pragma HLS stream variable = bank_1_mag_buf depth = 32
#pragma HLS aggregate bit variable = bank_1_mag_buf

  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_2("from_img_bank_0_to_img_offset_2");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_2 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_2
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_0("from_img_bank_0_to_img_offset_0");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_0 depth = 3
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_0
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_3("from_img_bank_0_to_img_offset_3");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_3 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_3
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_1("from_img_bank_0_to_img_offset_1");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_1 depth = 3
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_1
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_4("from_img_bank_0_to_img_offset_4");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_4 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_4
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_5("from_img_bank_0_to_img_offset_5");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_5 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_5
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_6("from_img_bank_0_to_img_offset_6");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_6 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_6
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_7("from_img_bank_0_to_img_offset_7");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_7 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_7
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_8("from_img_bank_0_to_img_offset_8");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_8 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_8
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_9("from_img_bank_0_to_img_offset_9");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_9 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_9
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_10("from_img_bank_0_to_img_offset_10");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_10 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_10
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_11("from_img_bank_0_to_img_offset_11");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_11 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_11
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_12("from_img_bank_0_to_img_offset_12");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_12 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_12
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_13("from_img_bank_0_to_img_offset_13");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_13 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_13
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_14("from_img_bank_0_to_img_offset_14");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_14 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_14
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_15("from_img_bank_0_to_img_offset_15");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_15 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_15
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_16("from_img_bank_0_to_img_offset_16");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_16 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_16
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_17("from_img_bank_0_to_img_offset_17");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_17 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_17
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_18("from_img_bank_0_to_img_offset_18");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_18 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_18
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_19("from_img_bank_0_to_img_offset_19");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_19 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_19
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_20("from_img_bank_0_to_img_offset_20");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_20 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_20
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_21("from_img_bank_0_to_img_offset_21");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_21 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_21
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_22("from_img_bank_0_to_img_offset_22");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_22 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_22
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_23("from_img_bank_0_to_img_offset_23");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_23 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_23
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_24("from_img_bank_0_to_img_offset_24");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_24 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_24
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_25("from_img_bank_0_to_img_offset_25");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_25 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_25
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_26("from_img_bank_0_to_img_offset_26");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_26 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_26
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_27("from_img_bank_0_to_img_offset_27");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_27 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_27
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_28("from_img_bank_0_to_img_offset_28");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_28 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_28
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_29("from_img_bank_0_to_img_offset_29");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_29 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_29
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_30("from_img_bank_0_to_img_offset_30");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_30 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_30
  hls::stream<Data<int16_t>> from_img_bank_0_to_img_offset_31("from_img_bank_0_to_img_offset_31");
#pragma HLS stream variable = from_img_bank_0_to_img_offset_31 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_img_offset_31
  hls::stream<Data<int16_t>> from_img_offset_2_to_img_offset_1026("from_img_offset_2_to_img_offset_1026");
#pragma HLS stream variable = from_img_offset_2_to_img_offset_1026 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2_to_img_offset_1026
  hls::stream<Data<int16_t>> from_img_offset_2_to_mag_x_pe_31("from_img_offset_2_to_mag_x_pe_31");
#pragma HLS stream variable = from_img_offset_2_to_mag_x_pe_31 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_2_to_mag_x_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2_to_mag_x_pe_29("from_img_offset_2_to_mag_x_pe_29");
#pragma HLS stream variable = from_img_offset_2_to_mag_x_pe_29 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_2_to_mag_x_pe_29
  hls::stream<Data<int16_t>> from_img_offset_2_to_mag_y_pe_31("from_img_offset_2_to_mag_y_pe_31");
#pragma HLS stream variable = from_img_offset_2_to_mag_y_pe_31 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_2_to_mag_y_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2_to_mag_y_pe_30("from_img_offset_2_to_mag_y_pe_30");
#pragma HLS stream variable = from_img_offset_2_to_mag_y_pe_30 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_2_to_mag_y_pe_30
  hls::stream<Data<int16_t>> from_img_offset_2_to_mag_y_pe_29("from_img_offset_2_to_mag_y_pe_29");
#pragma HLS stream variable = from_img_offset_2_to_mag_y_pe_29 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_2_to_mag_y_pe_29
  hls::stream<Data<int16_t>> from_img_offset_0_to_img_offset_32("from_img_offset_0_to_img_offset_32");
#pragma HLS stream variable = from_img_offset_0_to_img_offset_32 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_0_to_img_offset_32
  hls::stream<Data<int16_t>> from_img_offset_0_to_mag_x_pe_31("from_img_offset_0_to_mag_x_pe_31");
#pragma HLS stream variable = from_img_offset_0_to_mag_x_pe_31 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_0_to_mag_x_pe_31
  hls::stream<Data<int16_t>> from_img_offset_0_to_mag_y_pe_31("from_img_offset_0_to_mag_y_pe_31");
#pragma HLS stream variable = from_img_offset_0_to_mag_y_pe_31 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_0_to_mag_y_pe_31
  hls::stream<Data<int16_t>> from_img_offset_3_to_img_offset_1027("from_img_offset_3_to_img_offset_1027");
#pragma HLS stream variable = from_img_offset_3_to_img_offset_1027 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_3_to_img_offset_1027
  hls::stream<Data<int16_t>> from_img_offset_3_to_mag_x_pe_30("from_img_offset_3_to_mag_x_pe_30");
#pragma HLS stream variable = from_img_offset_3_to_mag_x_pe_30 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_3_to_mag_x_pe_30
  hls::stream<Data<int16_t>> from_img_offset_3_to_mag_x_pe_28("from_img_offset_3_to_mag_x_pe_28");
#pragma HLS stream variable = from_img_offset_3_to_mag_x_pe_28 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_3_to_mag_x_pe_28
  hls::stream<Data<int16_t>> from_img_offset_3_to_mag_y_pe_30("from_img_offset_3_to_mag_y_pe_30");
#pragma HLS stream variable = from_img_offset_3_to_mag_y_pe_30 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_3_to_mag_y_pe_30
  hls::stream<Data<int16_t>> from_img_offset_3_to_mag_y_pe_29("from_img_offset_3_to_mag_y_pe_29");
#pragma HLS stream variable = from_img_offset_3_to_mag_y_pe_29 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_3_to_mag_y_pe_29
  hls::stream<Data<int16_t>> from_img_offset_3_to_mag_y_pe_28("from_img_offset_3_to_mag_y_pe_28");
#pragma HLS stream variable = from_img_offset_3_to_mag_y_pe_28 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_3_to_mag_y_pe_28
  hls::stream<Data<int16_t>> from_img_offset_1_to_img_offset_33("from_img_offset_1_to_img_offset_33");
#pragma HLS stream variable = from_img_offset_1_to_img_offset_33 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1_to_img_offset_33
  hls::stream<Data<int16_t>> from_img_offset_1_to_mag_x_pe_30("from_img_offset_1_to_mag_x_pe_30");
#pragma HLS stream variable = from_img_offset_1_to_mag_x_pe_30 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_1_to_mag_x_pe_30
  hls::stream<Data<int16_t>> from_img_offset_1_to_mag_y_pe_31("from_img_offset_1_to_mag_y_pe_31");
#pragma HLS stream variable = from_img_offset_1_to_mag_y_pe_31 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_1_to_mag_y_pe_31
  hls::stream<Data<int16_t>> from_img_offset_1_to_mag_y_pe_30("from_img_offset_1_to_mag_y_pe_30");
#pragma HLS stream variable = from_img_offset_1_to_mag_y_pe_30 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_1_to_mag_y_pe_30
  hls::stream<Data<int16_t>> from_img_offset_4_to_img_offset_1028("from_img_offset_4_to_img_offset_1028");
#pragma HLS stream variable = from_img_offset_4_to_img_offset_1028 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_4_to_img_offset_1028
  hls::stream<Data<int16_t>> from_img_offset_4_to_mag_x_pe_29("from_img_offset_4_to_mag_x_pe_29");
#pragma HLS stream variable = from_img_offset_4_to_mag_x_pe_29 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_4_to_mag_x_pe_29
  hls::stream<Data<int16_t>> from_img_offset_4_to_mag_x_pe_27("from_img_offset_4_to_mag_x_pe_27");
#pragma HLS stream variable = from_img_offset_4_to_mag_x_pe_27 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_4_to_mag_x_pe_27
  hls::stream<Data<int16_t>> from_img_offset_4_to_mag_y_pe_29("from_img_offset_4_to_mag_y_pe_29");
#pragma HLS stream variable = from_img_offset_4_to_mag_y_pe_29 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_4_to_mag_y_pe_29
  hls::stream<Data<int16_t>> from_img_offset_4_to_mag_y_pe_28("from_img_offset_4_to_mag_y_pe_28");
#pragma HLS stream variable = from_img_offset_4_to_mag_y_pe_28 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_4_to_mag_y_pe_28
  hls::stream<Data<int16_t>> from_img_offset_4_to_mag_y_pe_27("from_img_offset_4_to_mag_y_pe_27");
#pragma HLS stream variable = from_img_offset_4_to_mag_y_pe_27 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_4_to_mag_y_pe_27
  hls::stream<Data<int16_t>> from_img_offset_5_to_img_offset_1029("from_img_offset_5_to_img_offset_1029");
#pragma HLS stream variable = from_img_offset_5_to_img_offset_1029 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_5_to_img_offset_1029
  hls::stream<Data<int16_t>> from_img_offset_5_to_mag_x_pe_28("from_img_offset_5_to_mag_x_pe_28");
#pragma HLS stream variable = from_img_offset_5_to_mag_x_pe_28 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_5_to_mag_x_pe_28
  hls::stream<Data<int16_t>> from_img_offset_5_to_mag_x_pe_26("from_img_offset_5_to_mag_x_pe_26");
#pragma HLS stream variable = from_img_offset_5_to_mag_x_pe_26 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_5_to_mag_x_pe_26
  hls::stream<Data<int16_t>> from_img_offset_5_to_mag_y_pe_28("from_img_offset_5_to_mag_y_pe_28");
#pragma HLS stream variable = from_img_offset_5_to_mag_y_pe_28 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_5_to_mag_y_pe_28
  hls::stream<Data<int16_t>> from_img_offset_5_to_mag_y_pe_27("from_img_offset_5_to_mag_y_pe_27");
#pragma HLS stream variable = from_img_offset_5_to_mag_y_pe_27 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_5_to_mag_y_pe_27
  hls::stream<Data<int16_t>> from_img_offset_5_to_mag_y_pe_26("from_img_offset_5_to_mag_y_pe_26");
#pragma HLS stream variable = from_img_offset_5_to_mag_y_pe_26 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_5_to_mag_y_pe_26
  hls::stream<Data<int16_t>> from_img_offset_6_to_img_offset_1030("from_img_offset_6_to_img_offset_1030");
#pragma HLS stream variable = from_img_offset_6_to_img_offset_1030 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_6_to_img_offset_1030
  hls::stream<Data<int16_t>> from_img_offset_6_to_mag_x_pe_27("from_img_offset_6_to_mag_x_pe_27");
#pragma HLS stream variable = from_img_offset_6_to_mag_x_pe_27 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_6_to_mag_x_pe_27
  hls::stream<Data<int16_t>> from_img_offset_6_to_mag_x_pe_25("from_img_offset_6_to_mag_x_pe_25");
#pragma HLS stream variable = from_img_offset_6_to_mag_x_pe_25 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_6_to_mag_x_pe_25
  hls::stream<Data<int16_t>> from_img_offset_6_to_mag_y_pe_27("from_img_offset_6_to_mag_y_pe_27");
#pragma HLS stream variable = from_img_offset_6_to_mag_y_pe_27 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_6_to_mag_y_pe_27
  hls::stream<Data<int16_t>> from_img_offset_6_to_mag_y_pe_26("from_img_offset_6_to_mag_y_pe_26");
#pragma HLS stream variable = from_img_offset_6_to_mag_y_pe_26 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_6_to_mag_y_pe_26
  hls::stream<Data<int16_t>> from_img_offset_6_to_mag_y_pe_25("from_img_offset_6_to_mag_y_pe_25");
#pragma HLS stream variable = from_img_offset_6_to_mag_y_pe_25 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_6_to_mag_y_pe_25
  hls::stream<Data<int16_t>> from_img_offset_7_to_img_offset_1031("from_img_offset_7_to_img_offset_1031");
#pragma HLS stream variable = from_img_offset_7_to_img_offset_1031 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_7_to_img_offset_1031
  hls::stream<Data<int16_t>> from_img_offset_7_to_mag_x_pe_26("from_img_offset_7_to_mag_x_pe_26");
#pragma HLS stream variable = from_img_offset_7_to_mag_x_pe_26 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_7_to_mag_x_pe_26
  hls::stream<Data<int16_t>> from_img_offset_7_to_mag_x_pe_24("from_img_offset_7_to_mag_x_pe_24");
#pragma HLS stream variable = from_img_offset_7_to_mag_x_pe_24 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_7_to_mag_x_pe_24
  hls::stream<Data<int16_t>> from_img_offset_7_to_mag_y_pe_26("from_img_offset_7_to_mag_y_pe_26");
#pragma HLS stream variable = from_img_offset_7_to_mag_y_pe_26 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_7_to_mag_y_pe_26
  hls::stream<Data<int16_t>> from_img_offset_7_to_mag_y_pe_25("from_img_offset_7_to_mag_y_pe_25");
#pragma HLS stream variable = from_img_offset_7_to_mag_y_pe_25 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_7_to_mag_y_pe_25
  hls::stream<Data<int16_t>> from_img_offset_7_to_mag_y_pe_24("from_img_offset_7_to_mag_y_pe_24");
#pragma HLS stream variable = from_img_offset_7_to_mag_y_pe_24 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_7_to_mag_y_pe_24
  hls::stream<Data<int16_t>> from_img_offset_8_to_img_offset_1032("from_img_offset_8_to_img_offset_1032");
#pragma HLS stream variable = from_img_offset_8_to_img_offset_1032 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_8_to_img_offset_1032
  hls::stream<Data<int16_t>> from_img_offset_8_to_mag_x_pe_25("from_img_offset_8_to_mag_x_pe_25");
#pragma HLS stream variable = from_img_offset_8_to_mag_x_pe_25 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_8_to_mag_x_pe_25
  hls::stream<Data<int16_t>> from_img_offset_8_to_mag_x_pe_23("from_img_offset_8_to_mag_x_pe_23");
#pragma HLS stream variable = from_img_offset_8_to_mag_x_pe_23 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_8_to_mag_x_pe_23
  hls::stream<Data<int16_t>> from_img_offset_8_to_mag_y_pe_25("from_img_offset_8_to_mag_y_pe_25");
#pragma HLS stream variable = from_img_offset_8_to_mag_y_pe_25 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_8_to_mag_y_pe_25
  hls::stream<Data<int16_t>> from_img_offset_8_to_mag_y_pe_24("from_img_offset_8_to_mag_y_pe_24");
#pragma HLS stream variable = from_img_offset_8_to_mag_y_pe_24 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_8_to_mag_y_pe_24
  hls::stream<Data<int16_t>> from_img_offset_8_to_mag_y_pe_23("from_img_offset_8_to_mag_y_pe_23");
#pragma HLS stream variable = from_img_offset_8_to_mag_y_pe_23 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_8_to_mag_y_pe_23
  hls::stream<Data<int16_t>> from_img_offset_9_to_img_offset_1033("from_img_offset_9_to_img_offset_1033");
#pragma HLS stream variable = from_img_offset_9_to_img_offset_1033 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_9_to_img_offset_1033
  hls::stream<Data<int16_t>> from_img_offset_9_to_mag_x_pe_24("from_img_offset_9_to_mag_x_pe_24");
#pragma HLS stream variable = from_img_offset_9_to_mag_x_pe_24 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_9_to_mag_x_pe_24
  hls::stream<Data<int16_t>> from_img_offset_9_to_mag_x_pe_22("from_img_offset_9_to_mag_x_pe_22");
#pragma HLS stream variable = from_img_offset_9_to_mag_x_pe_22 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_9_to_mag_x_pe_22
  hls::stream<Data<int16_t>> from_img_offset_9_to_mag_y_pe_24("from_img_offset_9_to_mag_y_pe_24");
#pragma HLS stream variable = from_img_offset_9_to_mag_y_pe_24 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_9_to_mag_y_pe_24
  hls::stream<Data<int16_t>> from_img_offset_9_to_mag_y_pe_23("from_img_offset_9_to_mag_y_pe_23");
#pragma HLS stream variable = from_img_offset_9_to_mag_y_pe_23 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_9_to_mag_y_pe_23
  hls::stream<Data<int16_t>> from_img_offset_9_to_mag_y_pe_22("from_img_offset_9_to_mag_y_pe_22");
#pragma HLS stream variable = from_img_offset_9_to_mag_y_pe_22 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_9_to_mag_y_pe_22
  hls::stream<Data<int16_t>> from_img_offset_10_to_img_offset_1034("from_img_offset_10_to_img_offset_1034");
#pragma HLS stream variable = from_img_offset_10_to_img_offset_1034 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_10_to_img_offset_1034
  hls::stream<Data<int16_t>> from_img_offset_10_to_mag_x_pe_23("from_img_offset_10_to_mag_x_pe_23");
#pragma HLS stream variable = from_img_offset_10_to_mag_x_pe_23 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_10_to_mag_x_pe_23
  hls::stream<Data<int16_t>> from_img_offset_10_to_mag_x_pe_21("from_img_offset_10_to_mag_x_pe_21");
#pragma HLS stream variable = from_img_offset_10_to_mag_x_pe_21 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_10_to_mag_x_pe_21
  hls::stream<Data<int16_t>> from_img_offset_10_to_mag_y_pe_23("from_img_offset_10_to_mag_y_pe_23");
#pragma HLS stream variable = from_img_offset_10_to_mag_y_pe_23 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_10_to_mag_y_pe_23
  hls::stream<Data<int16_t>> from_img_offset_10_to_mag_y_pe_22("from_img_offset_10_to_mag_y_pe_22");
#pragma HLS stream variable = from_img_offset_10_to_mag_y_pe_22 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_10_to_mag_y_pe_22
  hls::stream<Data<int16_t>> from_img_offset_10_to_mag_y_pe_21("from_img_offset_10_to_mag_y_pe_21");
#pragma HLS stream variable = from_img_offset_10_to_mag_y_pe_21 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_10_to_mag_y_pe_21
  hls::stream<Data<int16_t>> from_img_offset_11_to_img_offset_1035("from_img_offset_11_to_img_offset_1035");
#pragma HLS stream variable = from_img_offset_11_to_img_offset_1035 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_11_to_img_offset_1035
  hls::stream<Data<int16_t>> from_img_offset_11_to_mag_x_pe_22("from_img_offset_11_to_mag_x_pe_22");
#pragma HLS stream variable = from_img_offset_11_to_mag_x_pe_22 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_11_to_mag_x_pe_22
  hls::stream<Data<int16_t>> from_img_offset_11_to_mag_x_pe_20("from_img_offset_11_to_mag_x_pe_20");
#pragma HLS stream variable = from_img_offset_11_to_mag_x_pe_20 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_11_to_mag_x_pe_20
  hls::stream<Data<int16_t>> from_img_offset_11_to_mag_y_pe_22("from_img_offset_11_to_mag_y_pe_22");
#pragma HLS stream variable = from_img_offset_11_to_mag_y_pe_22 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_11_to_mag_y_pe_22
  hls::stream<Data<int16_t>> from_img_offset_11_to_mag_y_pe_21("from_img_offset_11_to_mag_y_pe_21");
#pragma HLS stream variable = from_img_offset_11_to_mag_y_pe_21 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_11_to_mag_y_pe_21
  hls::stream<Data<int16_t>> from_img_offset_11_to_mag_y_pe_20("from_img_offset_11_to_mag_y_pe_20");
#pragma HLS stream variable = from_img_offset_11_to_mag_y_pe_20 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_11_to_mag_y_pe_20
  hls::stream<Data<int16_t>> from_img_offset_12_to_img_offset_1036("from_img_offset_12_to_img_offset_1036");
#pragma HLS stream variable = from_img_offset_12_to_img_offset_1036 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_12_to_img_offset_1036
  hls::stream<Data<int16_t>> from_img_offset_12_to_mag_x_pe_21("from_img_offset_12_to_mag_x_pe_21");
#pragma HLS stream variable = from_img_offset_12_to_mag_x_pe_21 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_12_to_mag_x_pe_21
  hls::stream<Data<int16_t>> from_img_offset_12_to_mag_x_pe_19("from_img_offset_12_to_mag_x_pe_19");
#pragma HLS stream variable = from_img_offset_12_to_mag_x_pe_19 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_12_to_mag_x_pe_19
  hls::stream<Data<int16_t>> from_img_offset_12_to_mag_y_pe_21("from_img_offset_12_to_mag_y_pe_21");
#pragma HLS stream variable = from_img_offset_12_to_mag_y_pe_21 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_12_to_mag_y_pe_21
  hls::stream<Data<int16_t>> from_img_offset_12_to_mag_y_pe_20("from_img_offset_12_to_mag_y_pe_20");
#pragma HLS stream variable = from_img_offset_12_to_mag_y_pe_20 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_12_to_mag_y_pe_20
  hls::stream<Data<int16_t>> from_img_offset_12_to_mag_y_pe_19("from_img_offset_12_to_mag_y_pe_19");
#pragma HLS stream variable = from_img_offset_12_to_mag_y_pe_19 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_12_to_mag_y_pe_19
  hls::stream<Data<int16_t>> from_img_offset_13_to_img_offset_1037("from_img_offset_13_to_img_offset_1037");
#pragma HLS stream variable = from_img_offset_13_to_img_offset_1037 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_13_to_img_offset_1037
  hls::stream<Data<int16_t>> from_img_offset_13_to_mag_x_pe_20("from_img_offset_13_to_mag_x_pe_20");
#pragma HLS stream variable = from_img_offset_13_to_mag_x_pe_20 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_13_to_mag_x_pe_20
  hls::stream<Data<int16_t>> from_img_offset_13_to_mag_x_pe_18("from_img_offset_13_to_mag_x_pe_18");
#pragma HLS stream variable = from_img_offset_13_to_mag_x_pe_18 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_13_to_mag_x_pe_18
  hls::stream<Data<int16_t>> from_img_offset_13_to_mag_y_pe_20("from_img_offset_13_to_mag_y_pe_20");
#pragma HLS stream variable = from_img_offset_13_to_mag_y_pe_20 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_13_to_mag_y_pe_20
  hls::stream<Data<int16_t>> from_img_offset_13_to_mag_y_pe_19("from_img_offset_13_to_mag_y_pe_19");
#pragma HLS stream variable = from_img_offset_13_to_mag_y_pe_19 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_13_to_mag_y_pe_19
  hls::stream<Data<int16_t>> from_img_offset_13_to_mag_y_pe_18("from_img_offset_13_to_mag_y_pe_18");
#pragma HLS stream variable = from_img_offset_13_to_mag_y_pe_18 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_13_to_mag_y_pe_18
  hls::stream<Data<int16_t>> from_img_offset_14_to_img_offset_1038("from_img_offset_14_to_img_offset_1038");
#pragma HLS stream variable = from_img_offset_14_to_img_offset_1038 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_14_to_img_offset_1038
  hls::stream<Data<int16_t>> from_img_offset_14_to_mag_x_pe_19("from_img_offset_14_to_mag_x_pe_19");
#pragma HLS stream variable = from_img_offset_14_to_mag_x_pe_19 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_14_to_mag_x_pe_19
  hls::stream<Data<int16_t>> from_img_offset_14_to_mag_x_pe_17("from_img_offset_14_to_mag_x_pe_17");
#pragma HLS stream variable = from_img_offset_14_to_mag_x_pe_17 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_14_to_mag_x_pe_17
  hls::stream<Data<int16_t>> from_img_offset_14_to_mag_y_pe_19("from_img_offset_14_to_mag_y_pe_19");
#pragma HLS stream variable = from_img_offset_14_to_mag_y_pe_19 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_14_to_mag_y_pe_19
  hls::stream<Data<int16_t>> from_img_offset_14_to_mag_y_pe_18("from_img_offset_14_to_mag_y_pe_18");
#pragma HLS stream variable = from_img_offset_14_to_mag_y_pe_18 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_14_to_mag_y_pe_18
  hls::stream<Data<int16_t>> from_img_offset_14_to_mag_y_pe_17("from_img_offset_14_to_mag_y_pe_17");
#pragma HLS stream variable = from_img_offset_14_to_mag_y_pe_17 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_14_to_mag_y_pe_17
  hls::stream<Data<int16_t>> from_img_offset_15_to_img_offset_1039("from_img_offset_15_to_img_offset_1039");
#pragma HLS stream variable = from_img_offset_15_to_img_offset_1039 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_15_to_img_offset_1039
  hls::stream<Data<int16_t>> from_img_offset_15_to_mag_x_pe_18("from_img_offset_15_to_mag_x_pe_18");
#pragma HLS stream variable = from_img_offset_15_to_mag_x_pe_18 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_15_to_mag_x_pe_18
  hls::stream<Data<int16_t>> from_img_offset_15_to_mag_x_pe_16("from_img_offset_15_to_mag_x_pe_16");
#pragma HLS stream variable = from_img_offset_15_to_mag_x_pe_16 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_15_to_mag_x_pe_16
  hls::stream<Data<int16_t>> from_img_offset_15_to_mag_y_pe_18("from_img_offset_15_to_mag_y_pe_18");
#pragma HLS stream variable = from_img_offset_15_to_mag_y_pe_18 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_15_to_mag_y_pe_18
  hls::stream<Data<int16_t>> from_img_offset_15_to_mag_y_pe_17("from_img_offset_15_to_mag_y_pe_17");
#pragma HLS stream variable = from_img_offset_15_to_mag_y_pe_17 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_15_to_mag_y_pe_17
  hls::stream<Data<int16_t>> from_img_offset_15_to_mag_y_pe_16("from_img_offset_15_to_mag_y_pe_16");
#pragma HLS stream variable = from_img_offset_15_to_mag_y_pe_16 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_15_to_mag_y_pe_16
  hls::stream<Data<int16_t>> from_img_offset_16_to_img_offset_1040("from_img_offset_16_to_img_offset_1040");
#pragma HLS stream variable = from_img_offset_16_to_img_offset_1040 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_16_to_img_offset_1040
  hls::stream<Data<int16_t>> from_img_offset_16_to_mag_x_pe_17("from_img_offset_16_to_mag_x_pe_17");
#pragma HLS stream variable = from_img_offset_16_to_mag_x_pe_17 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_16_to_mag_x_pe_17
  hls::stream<Data<int16_t>> from_img_offset_16_to_mag_x_pe_15("from_img_offset_16_to_mag_x_pe_15");
#pragma HLS stream variable = from_img_offset_16_to_mag_x_pe_15 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_16_to_mag_x_pe_15
  hls::stream<Data<int16_t>> from_img_offset_16_to_mag_y_pe_17("from_img_offset_16_to_mag_y_pe_17");
#pragma HLS stream variable = from_img_offset_16_to_mag_y_pe_17 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_16_to_mag_y_pe_17
  hls::stream<Data<int16_t>> from_img_offset_16_to_mag_y_pe_16("from_img_offset_16_to_mag_y_pe_16");
#pragma HLS stream variable = from_img_offset_16_to_mag_y_pe_16 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_16_to_mag_y_pe_16
  hls::stream<Data<int16_t>> from_img_offset_16_to_mag_y_pe_15("from_img_offset_16_to_mag_y_pe_15");
#pragma HLS stream variable = from_img_offset_16_to_mag_y_pe_15 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_16_to_mag_y_pe_15
  hls::stream<Data<int16_t>> from_img_offset_17_to_img_offset_1041("from_img_offset_17_to_img_offset_1041");
#pragma HLS stream variable = from_img_offset_17_to_img_offset_1041 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_17_to_img_offset_1041
  hls::stream<Data<int16_t>> from_img_offset_17_to_mag_x_pe_16("from_img_offset_17_to_mag_x_pe_16");
#pragma HLS stream variable = from_img_offset_17_to_mag_x_pe_16 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_17_to_mag_x_pe_16
  hls::stream<Data<int16_t>> from_img_offset_17_to_mag_x_pe_14("from_img_offset_17_to_mag_x_pe_14");
#pragma HLS stream variable = from_img_offset_17_to_mag_x_pe_14 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_17_to_mag_x_pe_14
  hls::stream<Data<int16_t>> from_img_offset_17_to_mag_y_pe_16("from_img_offset_17_to_mag_y_pe_16");
#pragma HLS stream variable = from_img_offset_17_to_mag_y_pe_16 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_17_to_mag_y_pe_16
  hls::stream<Data<int16_t>> from_img_offset_17_to_mag_y_pe_15("from_img_offset_17_to_mag_y_pe_15");
#pragma HLS stream variable = from_img_offset_17_to_mag_y_pe_15 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_17_to_mag_y_pe_15
  hls::stream<Data<int16_t>> from_img_offset_17_to_mag_y_pe_14("from_img_offset_17_to_mag_y_pe_14");
#pragma HLS stream variable = from_img_offset_17_to_mag_y_pe_14 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_17_to_mag_y_pe_14
  hls::stream<Data<int16_t>> from_img_offset_18_to_img_offset_1042("from_img_offset_18_to_img_offset_1042");
#pragma HLS stream variable = from_img_offset_18_to_img_offset_1042 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_18_to_img_offset_1042
  hls::stream<Data<int16_t>> from_img_offset_18_to_mag_x_pe_15("from_img_offset_18_to_mag_x_pe_15");
#pragma HLS stream variable = from_img_offset_18_to_mag_x_pe_15 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_18_to_mag_x_pe_15
  hls::stream<Data<int16_t>> from_img_offset_18_to_mag_x_pe_13("from_img_offset_18_to_mag_x_pe_13");
#pragma HLS stream variable = from_img_offset_18_to_mag_x_pe_13 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_18_to_mag_x_pe_13
  hls::stream<Data<int16_t>> from_img_offset_18_to_mag_y_pe_15("from_img_offset_18_to_mag_y_pe_15");
#pragma HLS stream variable = from_img_offset_18_to_mag_y_pe_15 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_18_to_mag_y_pe_15
  hls::stream<Data<int16_t>> from_img_offset_18_to_mag_y_pe_14("from_img_offset_18_to_mag_y_pe_14");
#pragma HLS stream variable = from_img_offset_18_to_mag_y_pe_14 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_18_to_mag_y_pe_14
  hls::stream<Data<int16_t>> from_img_offset_18_to_mag_y_pe_13("from_img_offset_18_to_mag_y_pe_13");
#pragma HLS stream variable = from_img_offset_18_to_mag_y_pe_13 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_18_to_mag_y_pe_13
  hls::stream<Data<int16_t>> from_img_offset_19_to_img_offset_1043("from_img_offset_19_to_img_offset_1043");
#pragma HLS stream variable = from_img_offset_19_to_img_offset_1043 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_19_to_img_offset_1043
  hls::stream<Data<int16_t>> from_img_offset_19_to_mag_x_pe_14("from_img_offset_19_to_mag_x_pe_14");
#pragma HLS stream variable = from_img_offset_19_to_mag_x_pe_14 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_19_to_mag_x_pe_14
  hls::stream<Data<int16_t>> from_img_offset_19_to_mag_x_pe_12("from_img_offset_19_to_mag_x_pe_12");
#pragma HLS stream variable = from_img_offset_19_to_mag_x_pe_12 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_19_to_mag_x_pe_12
  hls::stream<Data<int16_t>> from_img_offset_19_to_mag_y_pe_14("from_img_offset_19_to_mag_y_pe_14");
#pragma HLS stream variable = from_img_offset_19_to_mag_y_pe_14 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_19_to_mag_y_pe_14
  hls::stream<Data<int16_t>> from_img_offset_19_to_mag_y_pe_13("from_img_offset_19_to_mag_y_pe_13");
#pragma HLS stream variable = from_img_offset_19_to_mag_y_pe_13 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_19_to_mag_y_pe_13
  hls::stream<Data<int16_t>> from_img_offset_19_to_mag_y_pe_12("from_img_offset_19_to_mag_y_pe_12");
#pragma HLS stream variable = from_img_offset_19_to_mag_y_pe_12 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_19_to_mag_y_pe_12
  hls::stream<Data<int16_t>> from_img_offset_20_to_img_offset_1044("from_img_offset_20_to_img_offset_1044");
#pragma HLS stream variable = from_img_offset_20_to_img_offset_1044 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_20_to_img_offset_1044
  hls::stream<Data<int16_t>> from_img_offset_20_to_mag_x_pe_13("from_img_offset_20_to_mag_x_pe_13");
#pragma HLS stream variable = from_img_offset_20_to_mag_x_pe_13 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_20_to_mag_x_pe_13
  hls::stream<Data<int16_t>> from_img_offset_20_to_mag_x_pe_11("from_img_offset_20_to_mag_x_pe_11");
#pragma HLS stream variable = from_img_offset_20_to_mag_x_pe_11 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_20_to_mag_x_pe_11
  hls::stream<Data<int16_t>> from_img_offset_20_to_mag_y_pe_13("from_img_offset_20_to_mag_y_pe_13");
#pragma HLS stream variable = from_img_offset_20_to_mag_y_pe_13 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_20_to_mag_y_pe_13
  hls::stream<Data<int16_t>> from_img_offset_20_to_mag_y_pe_12("from_img_offset_20_to_mag_y_pe_12");
#pragma HLS stream variable = from_img_offset_20_to_mag_y_pe_12 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_20_to_mag_y_pe_12
  hls::stream<Data<int16_t>> from_img_offset_20_to_mag_y_pe_11("from_img_offset_20_to_mag_y_pe_11");
#pragma HLS stream variable = from_img_offset_20_to_mag_y_pe_11 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_20_to_mag_y_pe_11
  hls::stream<Data<int16_t>> from_img_offset_21_to_img_offset_1045("from_img_offset_21_to_img_offset_1045");
#pragma HLS stream variable = from_img_offset_21_to_img_offset_1045 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_21_to_img_offset_1045
  hls::stream<Data<int16_t>> from_img_offset_21_to_mag_x_pe_12("from_img_offset_21_to_mag_x_pe_12");
#pragma HLS stream variable = from_img_offset_21_to_mag_x_pe_12 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_21_to_mag_x_pe_12
  hls::stream<Data<int16_t>> from_img_offset_21_to_mag_x_pe_10("from_img_offset_21_to_mag_x_pe_10");
#pragma HLS stream variable = from_img_offset_21_to_mag_x_pe_10 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_21_to_mag_x_pe_10
  hls::stream<Data<int16_t>> from_img_offset_21_to_mag_y_pe_12("from_img_offset_21_to_mag_y_pe_12");
#pragma HLS stream variable = from_img_offset_21_to_mag_y_pe_12 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_21_to_mag_y_pe_12
  hls::stream<Data<int16_t>> from_img_offset_21_to_mag_y_pe_11("from_img_offset_21_to_mag_y_pe_11");
#pragma HLS stream variable = from_img_offset_21_to_mag_y_pe_11 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_21_to_mag_y_pe_11
  hls::stream<Data<int16_t>> from_img_offset_21_to_mag_y_pe_10("from_img_offset_21_to_mag_y_pe_10");
#pragma HLS stream variable = from_img_offset_21_to_mag_y_pe_10 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_21_to_mag_y_pe_10
  hls::stream<Data<int16_t>> from_img_offset_22_to_img_offset_1046("from_img_offset_22_to_img_offset_1046");
#pragma HLS stream variable = from_img_offset_22_to_img_offset_1046 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_22_to_img_offset_1046
  hls::stream<Data<int16_t>> from_img_offset_22_to_mag_x_pe_11("from_img_offset_22_to_mag_x_pe_11");
#pragma HLS stream variable = from_img_offset_22_to_mag_x_pe_11 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_22_to_mag_x_pe_11
  hls::stream<Data<int16_t>> from_img_offset_22_to_mag_x_pe_9("from_img_offset_22_to_mag_x_pe_9");
#pragma HLS stream variable = from_img_offset_22_to_mag_x_pe_9 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_22_to_mag_x_pe_9
  hls::stream<Data<int16_t>> from_img_offset_22_to_mag_y_pe_11("from_img_offset_22_to_mag_y_pe_11");
#pragma HLS stream variable = from_img_offset_22_to_mag_y_pe_11 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_22_to_mag_y_pe_11
  hls::stream<Data<int16_t>> from_img_offset_22_to_mag_y_pe_10("from_img_offset_22_to_mag_y_pe_10");
#pragma HLS stream variable = from_img_offset_22_to_mag_y_pe_10 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_22_to_mag_y_pe_10
  hls::stream<Data<int16_t>> from_img_offset_22_to_mag_y_pe_9("from_img_offset_22_to_mag_y_pe_9");
#pragma HLS stream variable = from_img_offset_22_to_mag_y_pe_9 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_22_to_mag_y_pe_9
  hls::stream<Data<int16_t>> from_img_offset_23_to_img_offset_1047("from_img_offset_23_to_img_offset_1047");
#pragma HLS stream variable = from_img_offset_23_to_img_offset_1047 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_23_to_img_offset_1047
  hls::stream<Data<int16_t>> from_img_offset_23_to_mag_x_pe_10("from_img_offset_23_to_mag_x_pe_10");
#pragma HLS stream variable = from_img_offset_23_to_mag_x_pe_10 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_23_to_mag_x_pe_10
  hls::stream<Data<int16_t>> from_img_offset_23_to_mag_x_pe_8("from_img_offset_23_to_mag_x_pe_8");
#pragma HLS stream variable = from_img_offset_23_to_mag_x_pe_8 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_23_to_mag_x_pe_8
  hls::stream<Data<int16_t>> from_img_offset_23_to_mag_y_pe_10("from_img_offset_23_to_mag_y_pe_10");
#pragma HLS stream variable = from_img_offset_23_to_mag_y_pe_10 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_23_to_mag_y_pe_10
  hls::stream<Data<int16_t>> from_img_offset_23_to_mag_y_pe_9("from_img_offset_23_to_mag_y_pe_9");
#pragma HLS stream variable = from_img_offset_23_to_mag_y_pe_9 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_23_to_mag_y_pe_9
  hls::stream<Data<int16_t>> from_img_offset_23_to_mag_y_pe_8("from_img_offset_23_to_mag_y_pe_8");
#pragma HLS stream variable = from_img_offset_23_to_mag_y_pe_8 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_23_to_mag_y_pe_8
  hls::stream<Data<int16_t>> from_img_offset_24_to_img_offset_1048("from_img_offset_24_to_img_offset_1048");
#pragma HLS stream variable = from_img_offset_24_to_img_offset_1048 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_24_to_img_offset_1048
  hls::stream<Data<int16_t>> from_img_offset_24_to_mag_x_pe_9("from_img_offset_24_to_mag_x_pe_9");
#pragma HLS stream variable = from_img_offset_24_to_mag_x_pe_9 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_24_to_mag_x_pe_9
  hls::stream<Data<int16_t>> from_img_offset_24_to_mag_x_pe_7("from_img_offset_24_to_mag_x_pe_7");
#pragma HLS stream variable = from_img_offset_24_to_mag_x_pe_7 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_24_to_mag_x_pe_7
  hls::stream<Data<int16_t>> from_img_offset_24_to_mag_y_pe_9("from_img_offset_24_to_mag_y_pe_9");
#pragma HLS stream variable = from_img_offset_24_to_mag_y_pe_9 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_24_to_mag_y_pe_9
  hls::stream<Data<int16_t>> from_img_offset_24_to_mag_y_pe_8("from_img_offset_24_to_mag_y_pe_8");
#pragma HLS stream variable = from_img_offset_24_to_mag_y_pe_8 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_24_to_mag_y_pe_8
  hls::stream<Data<int16_t>> from_img_offset_24_to_mag_y_pe_7("from_img_offset_24_to_mag_y_pe_7");
#pragma HLS stream variable = from_img_offset_24_to_mag_y_pe_7 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_24_to_mag_y_pe_7
  hls::stream<Data<int16_t>> from_img_offset_25_to_img_offset_1049("from_img_offset_25_to_img_offset_1049");
#pragma HLS stream variable = from_img_offset_25_to_img_offset_1049 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_25_to_img_offset_1049
  hls::stream<Data<int16_t>> from_img_offset_25_to_mag_x_pe_8("from_img_offset_25_to_mag_x_pe_8");
#pragma HLS stream variable = from_img_offset_25_to_mag_x_pe_8 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_25_to_mag_x_pe_8
  hls::stream<Data<int16_t>> from_img_offset_25_to_mag_x_pe_6("from_img_offset_25_to_mag_x_pe_6");
#pragma HLS stream variable = from_img_offset_25_to_mag_x_pe_6 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_25_to_mag_x_pe_6
  hls::stream<Data<int16_t>> from_img_offset_25_to_mag_y_pe_8("from_img_offset_25_to_mag_y_pe_8");
#pragma HLS stream variable = from_img_offset_25_to_mag_y_pe_8 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_25_to_mag_y_pe_8
  hls::stream<Data<int16_t>> from_img_offset_25_to_mag_y_pe_7("from_img_offset_25_to_mag_y_pe_7");
#pragma HLS stream variable = from_img_offset_25_to_mag_y_pe_7 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_25_to_mag_y_pe_7
  hls::stream<Data<int16_t>> from_img_offset_25_to_mag_y_pe_6("from_img_offset_25_to_mag_y_pe_6");
#pragma HLS stream variable = from_img_offset_25_to_mag_y_pe_6 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_25_to_mag_y_pe_6
  hls::stream<Data<int16_t>> from_img_offset_26_to_img_offset_1050("from_img_offset_26_to_img_offset_1050");
#pragma HLS stream variable = from_img_offset_26_to_img_offset_1050 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_26_to_img_offset_1050
  hls::stream<Data<int16_t>> from_img_offset_26_to_mag_x_pe_7("from_img_offset_26_to_mag_x_pe_7");
#pragma HLS stream variable = from_img_offset_26_to_mag_x_pe_7 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_26_to_mag_x_pe_7
  hls::stream<Data<int16_t>> from_img_offset_26_to_mag_x_pe_5("from_img_offset_26_to_mag_x_pe_5");
#pragma HLS stream variable = from_img_offset_26_to_mag_x_pe_5 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_26_to_mag_x_pe_5
  hls::stream<Data<int16_t>> from_img_offset_26_to_mag_y_pe_7("from_img_offset_26_to_mag_y_pe_7");
#pragma HLS stream variable = from_img_offset_26_to_mag_y_pe_7 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_26_to_mag_y_pe_7
  hls::stream<Data<int16_t>> from_img_offset_26_to_mag_y_pe_6("from_img_offset_26_to_mag_y_pe_6");
#pragma HLS stream variable = from_img_offset_26_to_mag_y_pe_6 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_26_to_mag_y_pe_6
  hls::stream<Data<int16_t>> from_img_offset_26_to_mag_y_pe_5("from_img_offset_26_to_mag_y_pe_5");
#pragma HLS stream variable = from_img_offset_26_to_mag_y_pe_5 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_26_to_mag_y_pe_5
  hls::stream<Data<int16_t>> from_img_offset_27_to_img_offset_1051("from_img_offset_27_to_img_offset_1051");
#pragma HLS stream variable = from_img_offset_27_to_img_offset_1051 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_27_to_img_offset_1051
  hls::stream<Data<int16_t>> from_img_offset_27_to_mag_x_pe_6("from_img_offset_27_to_mag_x_pe_6");
#pragma HLS stream variable = from_img_offset_27_to_mag_x_pe_6 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_27_to_mag_x_pe_6
  hls::stream<Data<int16_t>> from_img_offset_27_to_mag_x_pe_4("from_img_offset_27_to_mag_x_pe_4");
#pragma HLS stream variable = from_img_offset_27_to_mag_x_pe_4 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_27_to_mag_x_pe_4
  hls::stream<Data<int16_t>> from_img_offset_27_to_mag_y_pe_6("from_img_offset_27_to_mag_y_pe_6");
#pragma HLS stream variable = from_img_offset_27_to_mag_y_pe_6 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_27_to_mag_y_pe_6
  hls::stream<Data<int16_t>> from_img_offset_27_to_mag_y_pe_5("from_img_offset_27_to_mag_y_pe_5");
#pragma HLS stream variable = from_img_offset_27_to_mag_y_pe_5 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_27_to_mag_y_pe_5
  hls::stream<Data<int16_t>> from_img_offset_27_to_mag_y_pe_4("from_img_offset_27_to_mag_y_pe_4");
#pragma HLS stream variable = from_img_offset_27_to_mag_y_pe_4 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_27_to_mag_y_pe_4
  hls::stream<Data<int16_t>> from_img_offset_28_to_img_offset_1052("from_img_offset_28_to_img_offset_1052");
#pragma HLS stream variable = from_img_offset_28_to_img_offset_1052 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_28_to_img_offset_1052
  hls::stream<Data<int16_t>> from_img_offset_28_to_mag_x_pe_5("from_img_offset_28_to_mag_x_pe_5");
#pragma HLS stream variable = from_img_offset_28_to_mag_x_pe_5 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_28_to_mag_x_pe_5
  hls::stream<Data<int16_t>> from_img_offset_28_to_mag_x_pe_3("from_img_offset_28_to_mag_x_pe_3");
#pragma HLS stream variable = from_img_offset_28_to_mag_x_pe_3 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_28_to_mag_x_pe_3
  hls::stream<Data<int16_t>> from_img_offset_28_to_mag_y_pe_5("from_img_offset_28_to_mag_y_pe_5");
#pragma HLS stream variable = from_img_offset_28_to_mag_y_pe_5 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_28_to_mag_y_pe_5
  hls::stream<Data<int16_t>> from_img_offset_28_to_mag_y_pe_4("from_img_offset_28_to_mag_y_pe_4");
#pragma HLS stream variable = from_img_offset_28_to_mag_y_pe_4 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_28_to_mag_y_pe_4
  hls::stream<Data<int16_t>> from_img_offset_28_to_mag_y_pe_3("from_img_offset_28_to_mag_y_pe_3");
#pragma HLS stream variable = from_img_offset_28_to_mag_y_pe_3 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_28_to_mag_y_pe_3
  hls::stream<Data<int16_t>> from_img_offset_29_to_img_offset_1053("from_img_offset_29_to_img_offset_1053");
#pragma HLS stream variable = from_img_offset_29_to_img_offset_1053 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_29_to_img_offset_1053
  hls::stream<Data<int16_t>> from_img_offset_29_to_mag_x_pe_4("from_img_offset_29_to_mag_x_pe_4");
#pragma HLS stream variable = from_img_offset_29_to_mag_x_pe_4 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_29_to_mag_x_pe_4
  hls::stream<Data<int16_t>> from_img_offset_29_to_mag_x_pe_2("from_img_offset_29_to_mag_x_pe_2");
#pragma HLS stream variable = from_img_offset_29_to_mag_x_pe_2 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_29_to_mag_x_pe_2
  hls::stream<Data<int16_t>> from_img_offset_29_to_mag_y_pe_4("from_img_offset_29_to_mag_y_pe_4");
#pragma HLS stream variable = from_img_offset_29_to_mag_y_pe_4 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_29_to_mag_y_pe_4
  hls::stream<Data<int16_t>> from_img_offset_29_to_mag_y_pe_3("from_img_offset_29_to_mag_y_pe_3");
#pragma HLS stream variable = from_img_offset_29_to_mag_y_pe_3 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_29_to_mag_y_pe_3
  hls::stream<Data<int16_t>> from_img_offset_29_to_mag_y_pe_2("from_img_offset_29_to_mag_y_pe_2");
#pragma HLS stream variable = from_img_offset_29_to_mag_y_pe_2 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_29_to_mag_y_pe_2
  hls::stream<Data<int16_t>> from_img_offset_30_to_img_offset_1054("from_img_offset_30_to_img_offset_1054");
#pragma HLS stream variable = from_img_offset_30_to_img_offset_1054 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_30_to_img_offset_1054
  hls::stream<Data<int16_t>> from_img_offset_30_to_mag_x_pe_3("from_img_offset_30_to_mag_x_pe_3");
#pragma HLS stream variable = from_img_offset_30_to_mag_x_pe_3 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_30_to_mag_x_pe_3
  hls::stream<Data<int16_t>> from_img_offset_30_to_mag_x_pe_1("from_img_offset_30_to_mag_x_pe_1");
#pragma HLS stream variable = from_img_offset_30_to_mag_x_pe_1 depth = 9
#pragma HLS aggregate bit variable = from_img_offset_30_to_mag_x_pe_1
  hls::stream<Data<int16_t>> from_img_offset_30_to_mag_y_pe_3("from_img_offset_30_to_mag_y_pe_3");
#pragma HLS stream variable = from_img_offset_30_to_mag_y_pe_3 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_30_to_mag_y_pe_3
  hls::stream<Data<int16_t>> from_img_offset_30_to_mag_y_pe_2("from_img_offset_30_to_mag_y_pe_2");
#pragma HLS stream variable = from_img_offset_30_to_mag_y_pe_2 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_30_to_mag_y_pe_2
  hls::stream<Data<int16_t>> from_img_offset_30_to_mag_y_pe_1("from_img_offset_30_to_mag_y_pe_1");
#pragma HLS stream variable = from_img_offset_30_to_mag_y_pe_1 depth = 9
#pragma HLS aggregate bit variable = from_img_offset_30_to_mag_y_pe_1
  hls::stream<Data<int16_t>> from_img_offset_31_to_img_offset_1055("from_img_offset_31_to_img_offset_1055");
#pragma HLS stream variable = from_img_offset_31_to_img_offset_1055 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_31_to_img_offset_1055
  hls::stream<Data<int16_t>> from_img_offset_31_to_mag_x_pe_2("from_img_offset_31_to_mag_x_pe_2");
#pragma HLS stream variable = from_img_offset_31_to_mag_x_pe_2 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_31_to_mag_x_pe_2
  hls::stream<Data<int16_t>> from_img_offset_31_to_mag_x_pe_0("from_img_offset_31_to_mag_x_pe_0");
#pragma HLS stream variable = from_img_offset_31_to_mag_x_pe_0 depth = 9
#pragma HLS aggregate bit variable = from_img_offset_31_to_mag_x_pe_0
  hls::stream<Data<int16_t>> from_img_offset_31_to_mag_y_pe_2("from_img_offset_31_to_mag_y_pe_2");
#pragma HLS stream variable = from_img_offset_31_to_mag_y_pe_2 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_31_to_mag_y_pe_2
  hls::stream<Data<int16_t>> from_img_offset_31_to_mag_y_pe_1("from_img_offset_31_to_mag_y_pe_1");
#pragma HLS stream variable = from_img_offset_31_to_mag_y_pe_1 depth = 9
#pragma HLS aggregate bit variable = from_img_offset_31_to_mag_y_pe_1
  hls::stream<Data<int16_t>> from_img_offset_31_to_mag_y_pe_0("from_img_offset_31_to_mag_y_pe_0");
#pragma HLS stream variable = from_img_offset_31_to_mag_y_pe_0 depth = 9
#pragma HLS aggregate bit variable = from_img_offset_31_to_mag_y_pe_0
  hls::stream<Data<int16_t>> from_img_offset_1026_to_img_offset_2050("from_img_offset_1026_to_img_offset_2050");
#pragma HLS stream variable = from_img_offset_1026_to_img_offset_2050 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1026_to_img_offset_2050
  hls::stream<Data<int16_t>> from_img_offset_1026_to_mag_x_pe_31("from_img_offset_1026_to_mag_x_pe_31");
#pragma HLS stream variable = from_img_offset_1026_to_mag_x_pe_31 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1026_to_mag_x_pe_31
  hls::stream<Data<int16_t>> from_img_offset_1026_to_mag_x_pe_29("from_img_offset_1026_to_mag_x_pe_29");
#pragma HLS stream variable = from_img_offset_1026_to_mag_x_pe_29 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1026_to_mag_x_pe_29
  hls::stream<Data<int16_t>> from_img_offset_32_to_img_offset_1024("from_img_offset_32_to_img_offset_1024");
#pragma HLS stream variable = from_img_offset_32_to_img_offset_1024 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_32_to_img_offset_1024
  hls::stream<Data<int16_t>> from_img_offset_32_to_mag_x_pe_1("from_img_offset_32_to_mag_x_pe_1");
#pragma HLS stream variable = from_img_offset_32_to_mag_x_pe_1 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_32_to_mag_x_pe_1
  hls::stream<Data<int16_t>> from_img_offset_32_to_mag_y_pe_1("from_img_offset_32_to_mag_y_pe_1");
#pragma HLS stream variable = from_img_offset_32_to_mag_y_pe_1 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_32_to_mag_y_pe_1
  hls::stream<Data<int16_t>> from_img_offset_32_to_mag_y_pe_0("from_img_offset_32_to_mag_y_pe_0");
#pragma HLS stream variable = from_img_offset_32_to_mag_y_pe_0 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_32_to_mag_y_pe_0
  hls::stream<Data<int16_t>> from_img_offset_1027_to_img_offset_2051("from_img_offset_1027_to_img_offset_2051");
#pragma HLS stream variable = from_img_offset_1027_to_img_offset_2051 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1027_to_img_offset_2051
  hls::stream<Data<int16_t>> from_img_offset_1027_to_mag_x_pe_30("from_img_offset_1027_to_mag_x_pe_30");
#pragma HLS stream variable = from_img_offset_1027_to_mag_x_pe_30 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1027_to_mag_x_pe_30
  hls::stream<Data<int16_t>> from_img_offset_1027_to_mag_x_pe_28("from_img_offset_1027_to_mag_x_pe_28");
#pragma HLS stream variable = from_img_offset_1027_to_mag_x_pe_28 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1027_to_mag_x_pe_28
  hls::stream<Data<int16_t>> from_img_offset_33_to_img_offset_1025("from_img_offset_33_to_img_offset_1025");
#pragma HLS stream variable = from_img_offset_33_to_img_offset_1025 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_33_to_img_offset_1025
  hls::stream<Data<int16_t>> from_img_offset_33_to_mag_x_pe_0("from_img_offset_33_to_mag_x_pe_0");
#pragma HLS stream variable = from_img_offset_33_to_mag_x_pe_0 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_33_to_mag_x_pe_0
  hls::stream<Data<int16_t>> from_img_offset_33_to_mag_y_pe_0("from_img_offset_33_to_mag_y_pe_0");
#pragma HLS stream variable = from_img_offset_33_to_mag_y_pe_0 depth = 11
#pragma HLS aggregate bit variable = from_img_offset_33_to_mag_y_pe_0
  hls::stream<Data<int16_t>> from_img_offset_1028_to_img_offset_2052("from_img_offset_1028_to_img_offset_2052");
#pragma HLS stream variable = from_img_offset_1028_to_img_offset_2052 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1028_to_img_offset_2052
  hls::stream<Data<int16_t>> from_img_offset_1028_to_mag_x_pe_29("from_img_offset_1028_to_mag_x_pe_29");
#pragma HLS stream variable = from_img_offset_1028_to_mag_x_pe_29 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1028_to_mag_x_pe_29
  hls::stream<Data<int16_t>> from_img_offset_1028_to_mag_x_pe_27("from_img_offset_1028_to_mag_x_pe_27");
#pragma HLS stream variable = from_img_offset_1028_to_mag_x_pe_27 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1028_to_mag_x_pe_27
  hls::stream<Data<int16_t>> from_img_offset_1029_to_img_offset_2053("from_img_offset_1029_to_img_offset_2053");
#pragma HLS stream variable = from_img_offset_1029_to_img_offset_2053 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1029_to_img_offset_2053
  hls::stream<Data<int16_t>> from_img_offset_1029_to_mag_x_pe_28("from_img_offset_1029_to_mag_x_pe_28");
#pragma HLS stream variable = from_img_offset_1029_to_mag_x_pe_28 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1029_to_mag_x_pe_28
  hls::stream<Data<int16_t>> from_img_offset_1029_to_mag_x_pe_26("from_img_offset_1029_to_mag_x_pe_26");
#pragma HLS stream variable = from_img_offset_1029_to_mag_x_pe_26 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1029_to_mag_x_pe_26
  hls::stream<Data<int16_t>> from_img_offset_1030_to_img_offset_2054("from_img_offset_1030_to_img_offset_2054");
#pragma HLS stream variable = from_img_offset_1030_to_img_offset_2054 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1030_to_img_offset_2054
  hls::stream<Data<int16_t>> from_img_offset_1030_to_mag_x_pe_27("from_img_offset_1030_to_mag_x_pe_27");
#pragma HLS stream variable = from_img_offset_1030_to_mag_x_pe_27 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1030_to_mag_x_pe_27
  hls::stream<Data<int16_t>> from_img_offset_1030_to_mag_x_pe_25("from_img_offset_1030_to_mag_x_pe_25");
#pragma HLS stream variable = from_img_offset_1030_to_mag_x_pe_25 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1030_to_mag_x_pe_25
  hls::stream<Data<int16_t>> from_img_offset_1031_to_img_offset_2055("from_img_offset_1031_to_img_offset_2055");
#pragma HLS stream variable = from_img_offset_1031_to_img_offset_2055 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1031_to_img_offset_2055
  hls::stream<Data<int16_t>> from_img_offset_1031_to_mag_x_pe_26("from_img_offset_1031_to_mag_x_pe_26");
#pragma HLS stream variable = from_img_offset_1031_to_mag_x_pe_26 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1031_to_mag_x_pe_26
  hls::stream<Data<int16_t>> from_img_offset_1031_to_mag_x_pe_24("from_img_offset_1031_to_mag_x_pe_24");
#pragma HLS stream variable = from_img_offset_1031_to_mag_x_pe_24 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1031_to_mag_x_pe_24
  hls::stream<Data<int16_t>> from_img_offset_1032_to_img_offset_2056("from_img_offset_1032_to_img_offset_2056");
#pragma HLS stream variable = from_img_offset_1032_to_img_offset_2056 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1032_to_img_offset_2056
  hls::stream<Data<int16_t>> from_img_offset_1032_to_mag_x_pe_25("from_img_offset_1032_to_mag_x_pe_25");
#pragma HLS stream variable = from_img_offset_1032_to_mag_x_pe_25 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1032_to_mag_x_pe_25
  hls::stream<Data<int16_t>> from_img_offset_1032_to_mag_x_pe_23("from_img_offset_1032_to_mag_x_pe_23");
#pragma HLS stream variable = from_img_offset_1032_to_mag_x_pe_23 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1032_to_mag_x_pe_23
  hls::stream<Data<int16_t>> from_img_offset_1033_to_img_offset_2057("from_img_offset_1033_to_img_offset_2057");
#pragma HLS stream variable = from_img_offset_1033_to_img_offset_2057 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1033_to_img_offset_2057
  hls::stream<Data<int16_t>> from_img_offset_1033_to_mag_x_pe_24("from_img_offset_1033_to_mag_x_pe_24");
#pragma HLS stream variable = from_img_offset_1033_to_mag_x_pe_24 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1033_to_mag_x_pe_24
  hls::stream<Data<int16_t>> from_img_offset_1033_to_mag_x_pe_22("from_img_offset_1033_to_mag_x_pe_22");
#pragma HLS stream variable = from_img_offset_1033_to_mag_x_pe_22 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1033_to_mag_x_pe_22
  hls::stream<Data<int16_t>> from_img_offset_1034_to_img_offset_2058("from_img_offset_1034_to_img_offset_2058");
#pragma HLS stream variable = from_img_offset_1034_to_img_offset_2058 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1034_to_img_offset_2058
  hls::stream<Data<int16_t>> from_img_offset_1034_to_mag_x_pe_23("from_img_offset_1034_to_mag_x_pe_23");
#pragma HLS stream variable = from_img_offset_1034_to_mag_x_pe_23 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1034_to_mag_x_pe_23
  hls::stream<Data<int16_t>> from_img_offset_1034_to_mag_x_pe_21("from_img_offset_1034_to_mag_x_pe_21");
#pragma HLS stream variable = from_img_offset_1034_to_mag_x_pe_21 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1034_to_mag_x_pe_21
  hls::stream<Data<int16_t>> from_img_offset_1035_to_img_offset_2059("from_img_offset_1035_to_img_offset_2059");
#pragma HLS stream variable = from_img_offset_1035_to_img_offset_2059 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1035_to_img_offset_2059
  hls::stream<Data<int16_t>> from_img_offset_1035_to_mag_x_pe_22("from_img_offset_1035_to_mag_x_pe_22");
#pragma HLS stream variable = from_img_offset_1035_to_mag_x_pe_22 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1035_to_mag_x_pe_22
  hls::stream<Data<int16_t>> from_img_offset_1035_to_mag_x_pe_20("from_img_offset_1035_to_mag_x_pe_20");
#pragma HLS stream variable = from_img_offset_1035_to_mag_x_pe_20 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1035_to_mag_x_pe_20
  hls::stream<Data<int16_t>> from_img_offset_1036_to_img_offset_2060("from_img_offset_1036_to_img_offset_2060");
#pragma HLS stream variable = from_img_offset_1036_to_img_offset_2060 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1036_to_img_offset_2060
  hls::stream<Data<int16_t>> from_img_offset_1036_to_mag_x_pe_21("from_img_offset_1036_to_mag_x_pe_21");
#pragma HLS stream variable = from_img_offset_1036_to_mag_x_pe_21 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1036_to_mag_x_pe_21
  hls::stream<Data<int16_t>> from_img_offset_1036_to_mag_x_pe_19("from_img_offset_1036_to_mag_x_pe_19");
#pragma HLS stream variable = from_img_offset_1036_to_mag_x_pe_19 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1036_to_mag_x_pe_19
  hls::stream<Data<int16_t>> from_img_offset_1037_to_img_offset_2061("from_img_offset_1037_to_img_offset_2061");
#pragma HLS stream variable = from_img_offset_1037_to_img_offset_2061 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1037_to_img_offset_2061
  hls::stream<Data<int16_t>> from_img_offset_1037_to_mag_x_pe_20("from_img_offset_1037_to_mag_x_pe_20");
#pragma HLS stream variable = from_img_offset_1037_to_mag_x_pe_20 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1037_to_mag_x_pe_20
  hls::stream<Data<int16_t>> from_img_offset_1037_to_mag_x_pe_18("from_img_offset_1037_to_mag_x_pe_18");
#pragma HLS stream variable = from_img_offset_1037_to_mag_x_pe_18 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1037_to_mag_x_pe_18
  hls::stream<Data<int16_t>> from_img_offset_1038_to_img_offset_2062("from_img_offset_1038_to_img_offset_2062");
#pragma HLS stream variable = from_img_offset_1038_to_img_offset_2062 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1038_to_img_offset_2062
  hls::stream<Data<int16_t>> from_img_offset_1038_to_mag_x_pe_19("from_img_offset_1038_to_mag_x_pe_19");
#pragma HLS stream variable = from_img_offset_1038_to_mag_x_pe_19 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1038_to_mag_x_pe_19
  hls::stream<Data<int16_t>> from_img_offset_1038_to_mag_x_pe_17("from_img_offset_1038_to_mag_x_pe_17");
#pragma HLS stream variable = from_img_offset_1038_to_mag_x_pe_17 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1038_to_mag_x_pe_17
  hls::stream<Data<int16_t>> from_img_offset_1039_to_img_offset_2063("from_img_offset_1039_to_img_offset_2063");
#pragma HLS stream variable = from_img_offset_1039_to_img_offset_2063 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1039_to_img_offset_2063
  hls::stream<Data<int16_t>> from_img_offset_1039_to_mag_x_pe_18("from_img_offset_1039_to_mag_x_pe_18");
#pragma HLS stream variable = from_img_offset_1039_to_mag_x_pe_18 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1039_to_mag_x_pe_18
  hls::stream<Data<int16_t>> from_img_offset_1039_to_mag_x_pe_16("from_img_offset_1039_to_mag_x_pe_16");
#pragma HLS stream variable = from_img_offset_1039_to_mag_x_pe_16 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1039_to_mag_x_pe_16
  hls::stream<Data<int16_t>> from_img_offset_1040_to_img_offset_2064("from_img_offset_1040_to_img_offset_2064");
#pragma HLS stream variable = from_img_offset_1040_to_img_offset_2064 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1040_to_img_offset_2064
  hls::stream<Data<int16_t>> from_img_offset_1040_to_mag_x_pe_17("from_img_offset_1040_to_mag_x_pe_17");
#pragma HLS stream variable = from_img_offset_1040_to_mag_x_pe_17 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1040_to_mag_x_pe_17
  hls::stream<Data<int16_t>> from_img_offset_1040_to_mag_x_pe_15("from_img_offset_1040_to_mag_x_pe_15");
#pragma HLS stream variable = from_img_offset_1040_to_mag_x_pe_15 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1040_to_mag_x_pe_15
  hls::stream<Data<int16_t>> from_img_offset_1041_to_img_offset_2065("from_img_offset_1041_to_img_offset_2065");
#pragma HLS stream variable = from_img_offset_1041_to_img_offset_2065 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1041_to_img_offset_2065
  hls::stream<Data<int16_t>> from_img_offset_1041_to_mag_x_pe_16("from_img_offset_1041_to_mag_x_pe_16");
#pragma HLS stream variable = from_img_offset_1041_to_mag_x_pe_16 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1041_to_mag_x_pe_16
  hls::stream<Data<int16_t>> from_img_offset_1041_to_mag_x_pe_14("from_img_offset_1041_to_mag_x_pe_14");
#pragma HLS stream variable = from_img_offset_1041_to_mag_x_pe_14 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1041_to_mag_x_pe_14
  hls::stream<Data<int16_t>> from_img_offset_1042_to_img_offset_2066("from_img_offset_1042_to_img_offset_2066");
#pragma HLS stream variable = from_img_offset_1042_to_img_offset_2066 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1042_to_img_offset_2066
  hls::stream<Data<int16_t>> from_img_offset_1042_to_mag_x_pe_15("from_img_offset_1042_to_mag_x_pe_15");
#pragma HLS stream variable = from_img_offset_1042_to_mag_x_pe_15 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1042_to_mag_x_pe_15
  hls::stream<Data<int16_t>> from_img_offset_1042_to_mag_x_pe_13("from_img_offset_1042_to_mag_x_pe_13");
#pragma HLS stream variable = from_img_offset_1042_to_mag_x_pe_13 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1042_to_mag_x_pe_13
  hls::stream<Data<int16_t>> from_img_offset_1043_to_img_offset_2067("from_img_offset_1043_to_img_offset_2067");
#pragma HLS stream variable = from_img_offset_1043_to_img_offset_2067 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1043_to_img_offset_2067
  hls::stream<Data<int16_t>> from_img_offset_1043_to_mag_x_pe_14("from_img_offset_1043_to_mag_x_pe_14");
#pragma HLS stream variable = from_img_offset_1043_to_mag_x_pe_14 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1043_to_mag_x_pe_14
  hls::stream<Data<int16_t>> from_img_offset_1043_to_mag_x_pe_12("from_img_offset_1043_to_mag_x_pe_12");
#pragma HLS stream variable = from_img_offset_1043_to_mag_x_pe_12 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1043_to_mag_x_pe_12
  hls::stream<Data<int16_t>> from_img_offset_1044_to_img_offset_2068("from_img_offset_1044_to_img_offset_2068");
#pragma HLS stream variable = from_img_offset_1044_to_img_offset_2068 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1044_to_img_offset_2068
  hls::stream<Data<int16_t>> from_img_offset_1044_to_mag_x_pe_13("from_img_offset_1044_to_mag_x_pe_13");
#pragma HLS stream variable = from_img_offset_1044_to_mag_x_pe_13 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1044_to_mag_x_pe_13
  hls::stream<Data<int16_t>> from_img_offset_1044_to_mag_x_pe_11("from_img_offset_1044_to_mag_x_pe_11");
#pragma HLS stream variable = from_img_offset_1044_to_mag_x_pe_11 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1044_to_mag_x_pe_11
  hls::stream<Data<int16_t>> from_img_offset_1045_to_img_offset_2069("from_img_offset_1045_to_img_offset_2069");
#pragma HLS stream variable = from_img_offset_1045_to_img_offset_2069 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1045_to_img_offset_2069
  hls::stream<Data<int16_t>> from_img_offset_1045_to_mag_x_pe_12("from_img_offset_1045_to_mag_x_pe_12");
#pragma HLS stream variable = from_img_offset_1045_to_mag_x_pe_12 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1045_to_mag_x_pe_12
  hls::stream<Data<int16_t>> from_img_offset_1045_to_mag_x_pe_10("from_img_offset_1045_to_mag_x_pe_10");
#pragma HLS stream variable = from_img_offset_1045_to_mag_x_pe_10 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1045_to_mag_x_pe_10
  hls::stream<Data<int16_t>> from_img_offset_1046_to_img_offset_2070("from_img_offset_1046_to_img_offset_2070");
#pragma HLS stream variable = from_img_offset_1046_to_img_offset_2070 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1046_to_img_offset_2070
  hls::stream<Data<int16_t>> from_img_offset_1046_to_mag_x_pe_11("from_img_offset_1046_to_mag_x_pe_11");
#pragma HLS stream variable = from_img_offset_1046_to_mag_x_pe_11 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1046_to_mag_x_pe_11
  hls::stream<Data<int16_t>> from_img_offset_1046_to_mag_x_pe_9("from_img_offset_1046_to_mag_x_pe_9");
#pragma HLS stream variable = from_img_offset_1046_to_mag_x_pe_9 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1046_to_mag_x_pe_9
  hls::stream<Data<int16_t>> from_img_offset_1047_to_img_offset_2071("from_img_offset_1047_to_img_offset_2071");
#pragma HLS stream variable = from_img_offset_1047_to_img_offset_2071 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1047_to_img_offset_2071
  hls::stream<Data<int16_t>> from_img_offset_1047_to_mag_x_pe_10("from_img_offset_1047_to_mag_x_pe_10");
#pragma HLS stream variable = from_img_offset_1047_to_mag_x_pe_10 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1047_to_mag_x_pe_10
  hls::stream<Data<int16_t>> from_img_offset_1047_to_mag_x_pe_8("from_img_offset_1047_to_mag_x_pe_8");
#pragma HLS stream variable = from_img_offset_1047_to_mag_x_pe_8 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1047_to_mag_x_pe_8
  hls::stream<Data<int16_t>> from_img_offset_1048_to_img_offset_2072("from_img_offset_1048_to_img_offset_2072");
#pragma HLS stream variable = from_img_offset_1048_to_img_offset_2072 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1048_to_img_offset_2072
  hls::stream<Data<int16_t>> from_img_offset_1048_to_mag_x_pe_9("from_img_offset_1048_to_mag_x_pe_9");
#pragma HLS stream variable = from_img_offset_1048_to_mag_x_pe_9 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1048_to_mag_x_pe_9
  hls::stream<Data<int16_t>> from_img_offset_1048_to_mag_x_pe_7("from_img_offset_1048_to_mag_x_pe_7");
#pragma HLS stream variable = from_img_offset_1048_to_mag_x_pe_7 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1048_to_mag_x_pe_7
  hls::stream<Data<int16_t>> from_img_offset_1049_to_img_offset_2073("from_img_offset_1049_to_img_offset_2073");
#pragma HLS stream variable = from_img_offset_1049_to_img_offset_2073 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1049_to_img_offset_2073
  hls::stream<Data<int16_t>> from_img_offset_1049_to_mag_x_pe_8("from_img_offset_1049_to_mag_x_pe_8");
#pragma HLS stream variable = from_img_offset_1049_to_mag_x_pe_8 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1049_to_mag_x_pe_8
  hls::stream<Data<int16_t>> from_img_offset_1049_to_mag_x_pe_6("from_img_offset_1049_to_mag_x_pe_6");
#pragma HLS stream variable = from_img_offset_1049_to_mag_x_pe_6 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1049_to_mag_x_pe_6
  hls::stream<Data<int16_t>> from_img_offset_1050_to_img_offset_2074("from_img_offset_1050_to_img_offset_2074");
#pragma HLS stream variable = from_img_offset_1050_to_img_offset_2074 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1050_to_img_offset_2074
  hls::stream<Data<int16_t>> from_img_offset_1050_to_mag_x_pe_7("from_img_offset_1050_to_mag_x_pe_7");
#pragma HLS stream variable = from_img_offset_1050_to_mag_x_pe_7 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1050_to_mag_x_pe_7
  hls::stream<Data<int16_t>> from_img_offset_1050_to_mag_x_pe_5("from_img_offset_1050_to_mag_x_pe_5");
#pragma HLS stream variable = from_img_offset_1050_to_mag_x_pe_5 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1050_to_mag_x_pe_5
  hls::stream<Data<int16_t>> from_img_offset_1051_to_img_offset_2075("from_img_offset_1051_to_img_offset_2075");
#pragma HLS stream variable = from_img_offset_1051_to_img_offset_2075 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1051_to_img_offset_2075
  hls::stream<Data<int16_t>> from_img_offset_1051_to_mag_x_pe_6("from_img_offset_1051_to_mag_x_pe_6");
#pragma HLS stream variable = from_img_offset_1051_to_mag_x_pe_6 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1051_to_mag_x_pe_6
  hls::stream<Data<int16_t>> from_img_offset_1051_to_mag_x_pe_4("from_img_offset_1051_to_mag_x_pe_4");
#pragma HLS stream variable = from_img_offset_1051_to_mag_x_pe_4 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1051_to_mag_x_pe_4
  hls::stream<Data<int16_t>> from_img_offset_1052_to_img_offset_2076("from_img_offset_1052_to_img_offset_2076");
#pragma HLS stream variable = from_img_offset_1052_to_img_offset_2076 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1052_to_img_offset_2076
  hls::stream<Data<int16_t>> from_img_offset_1052_to_mag_x_pe_5("from_img_offset_1052_to_mag_x_pe_5");
#pragma HLS stream variable = from_img_offset_1052_to_mag_x_pe_5 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1052_to_mag_x_pe_5
  hls::stream<Data<int16_t>> from_img_offset_1052_to_mag_x_pe_3("from_img_offset_1052_to_mag_x_pe_3");
#pragma HLS stream variable = from_img_offset_1052_to_mag_x_pe_3 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1052_to_mag_x_pe_3
  hls::stream<Data<int16_t>> from_img_offset_1053_to_img_offset_2077("from_img_offset_1053_to_img_offset_2077");
#pragma HLS stream variable = from_img_offset_1053_to_img_offset_2077 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1053_to_img_offset_2077
  hls::stream<Data<int16_t>> from_img_offset_1053_to_mag_x_pe_4("from_img_offset_1053_to_mag_x_pe_4");
#pragma HLS stream variable = from_img_offset_1053_to_mag_x_pe_4 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1053_to_mag_x_pe_4
  hls::stream<Data<int16_t>> from_img_offset_1053_to_mag_x_pe_2("from_img_offset_1053_to_mag_x_pe_2");
#pragma HLS stream variable = from_img_offset_1053_to_mag_x_pe_2 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1053_to_mag_x_pe_2
  hls::stream<Data<int16_t>> from_img_offset_1054_to_img_offset_2078("from_img_offset_1054_to_img_offset_2078");
#pragma HLS stream variable = from_img_offset_1054_to_img_offset_2078 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1054_to_img_offset_2078
  hls::stream<Data<int16_t>> from_img_offset_1054_to_mag_x_pe_3("from_img_offset_1054_to_mag_x_pe_3");
#pragma HLS stream variable = from_img_offset_1054_to_mag_x_pe_3 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1054_to_mag_x_pe_3
  hls::stream<Data<int16_t>> from_img_offset_1054_to_mag_x_pe_1("from_img_offset_1054_to_mag_x_pe_1");
#pragma HLS stream variable = from_img_offset_1054_to_mag_x_pe_1 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_1054_to_mag_x_pe_1
  hls::stream<Data<int16_t>> from_img_offset_1055_to_img_offset_2079("from_img_offset_1055_to_img_offset_2079");
#pragma HLS stream variable = from_img_offset_1055_to_img_offset_2079 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1055_to_img_offset_2079
  hls::stream<Data<int16_t>> from_img_offset_1055_to_mag_x_pe_2("from_img_offset_1055_to_mag_x_pe_2");
#pragma HLS stream variable = from_img_offset_1055_to_mag_x_pe_2 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_1055_to_mag_x_pe_2
  hls::stream<Data<int16_t>> from_img_offset_1055_to_mag_x_pe_0("from_img_offset_1055_to_mag_x_pe_0");
#pragma HLS stream variable = from_img_offset_1055_to_mag_x_pe_0 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_1055_to_mag_x_pe_0
  hls::stream<Data<int16_t>> from_img_offset_2050_to_mag_x_pe_31("from_img_offset_2050_to_mag_x_pe_31");
#pragma HLS stream variable = from_img_offset_2050_to_mag_x_pe_31 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2050_to_mag_x_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2050_to_mag_x_pe_29("from_img_offset_2050_to_mag_x_pe_29");
#pragma HLS stream variable = from_img_offset_2050_to_mag_x_pe_29 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2050_to_mag_x_pe_29
  hls::stream<Data<int16_t>> from_img_offset_2050_to_mag_y_pe_31("from_img_offset_2050_to_mag_y_pe_31");
#pragma HLS stream variable = from_img_offset_2050_to_mag_y_pe_31 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2050_to_mag_y_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2050_to_mag_y_pe_30("from_img_offset_2050_to_mag_y_pe_30");
#pragma HLS stream variable = from_img_offset_2050_to_mag_y_pe_30 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2050_to_mag_y_pe_30
  hls::stream<Data<int16_t>> from_img_offset_2050_to_mag_y_pe_29("from_img_offset_2050_to_mag_y_pe_29");
#pragma HLS stream variable = from_img_offset_2050_to_mag_y_pe_29 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2050_to_mag_y_pe_29
  hls::stream<Data<int16_t>> from_img_offset_1024_to_img_offset_1056("from_img_offset_1024_to_img_offset_1056");
#pragma HLS stream variable = from_img_offset_1024_to_img_offset_1056 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1024_to_img_offset_1056
  hls::stream<Data<int16_t>> from_img_offset_1024_to_mag_x_pe_31("from_img_offset_1024_to_mag_x_pe_31");
#pragma HLS stream variable = from_img_offset_1024_to_mag_x_pe_31 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_1024_to_mag_x_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2051_to_mag_x_pe_30("from_img_offset_2051_to_mag_x_pe_30");
#pragma HLS stream variable = from_img_offset_2051_to_mag_x_pe_30 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2051_to_mag_x_pe_30
  hls::stream<Data<int16_t>> from_img_offset_2051_to_mag_x_pe_28("from_img_offset_2051_to_mag_x_pe_28");
#pragma HLS stream variable = from_img_offset_2051_to_mag_x_pe_28 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2051_to_mag_x_pe_28
  hls::stream<Data<int16_t>> from_img_offset_2051_to_mag_y_pe_30("from_img_offset_2051_to_mag_y_pe_30");
#pragma HLS stream variable = from_img_offset_2051_to_mag_y_pe_30 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2051_to_mag_y_pe_30
  hls::stream<Data<int16_t>> from_img_offset_2051_to_mag_y_pe_29("from_img_offset_2051_to_mag_y_pe_29");
#pragma HLS stream variable = from_img_offset_2051_to_mag_y_pe_29 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2051_to_mag_y_pe_29
  hls::stream<Data<int16_t>> from_img_offset_2051_to_mag_y_pe_28("from_img_offset_2051_to_mag_y_pe_28");
#pragma HLS stream variable = from_img_offset_2051_to_mag_y_pe_28 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2051_to_mag_y_pe_28
  hls::stream<Data<int16_t>> from_img_offset_1025_to_img_offset_1057("from_img_offset_1025_to_img_offset_1057");
#pragma HLS stream variable = from_img_offset_1025_to_img_offset_1057 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1025_to_img_offset_1057
  hls::stream<Data<int16_t>> from_img_offset_1025_to_mag_x_pe_30("from_img_offset_1025_to_mag_x_pe_30");
#pragma HLS stream variable = from_img_offset_1025_to_mag_x_pe_30 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_1025_to_mag_x_pe_30
  hls::stream<Data<int16_t>> from_img_offset_2052_to_mag_x_pe_29("from_img_offset_2052_to_mag_x_pe_29");
#pragma HLS stream variable = from_img_offset_2052_to_mag_x_pe_29 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2052_to_mag_x_pe_29
  hls::stream<Data<int16_t>> from_img_offset_2052_to_mag_x_pe_27("from_img_offset_2052_to_mag_x_pe_27");
#pragma HLS stream variable = from_img_offset_2052_to_mag_x_pe_27 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2052_to_mag_x_pe_27
  hls::stream<Data<int16_t>> from_img_offset_2052_to_mag_y_pe_29("from_img_offset_2052_to_mag_y_pe_29");
#pragma HLS stream variable = from_img_offset_2052_to_mag_y_pe_29 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2052_to_mag_y_pe_29
  hls::stream<Data<int16_t>> from_img_offset_2052_to_mag_y_pe_28("from_img_offset_2052_to_mag_y_pe_28");
#pragma HLS stream variable = from_img_offset_2052_to_mag_y_pe_28 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2052_to_mag_y_pe_28
  hls::stream<Data<int16_t>> from_img_offset_2052_to_mag_y_pe_27("from_img_offset_2052_to_mag_y_pe_27");
#pragma HLS stream variable = from_img_offset_2052_to_mag_y_pe_27 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2052_to_mag_y_pe_27
  hls::stream<Data<int16_t>> from_mag_x_pe_29_to_mag_x_offset_2("from_mag_x_pe_29_to_mag_x_offset_2");
#pragma HLS stream variable = from_mag_x_pe_29_to_mag_x_offset_2 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_29_to_mag_x_offset_2
  hls::stream<Data<uint16_t>> from_mag_y_pe_29_to_mag_y_offset_2("from_mag_y_pe_29_to_mag_y_offset_2");
#pragma HLS stream variable = from_mag_y_pe_29_to_mag_y_offset_2 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_29_to_mag_y_offset_2
  hls::stream<Data<int16_t>> from_mag_x_offset_2_to_mag_pe_29("from_mag_x_offset_2_to_mag_pe_29");
#pragma HLS stream variable = from_mag_x_offset_2_to_mag_pe_29 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_2_to_mag_pe_29
  hls::stream<Data<uint16_t>> from_mag_y_offset_2_to_mag_pe_29("from_mag_y_offset_2_to_mag_pe_29");
#pragma HLS stream variable = from_mag_y_offset_2_to_mag_pe_29 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_2_to_mag_pe_29
  hls::stream<Data<int16_t>> from_img_offset_2053_to_mag_x_pe_28("from_img_offset_2053_to_mag_x_pe_28");
#pragma HLS stream variable = from_img_offset_2053_to_mag_x_pe_28 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2053_to_mag_x_pe_28
  hls::stream<Data<int16_t>> from_img_offset_2053_to_mag_x_pe_26("from_img_offset_2053_to_mag_x_pe_26");
#pragma HLS stream variable = from_img_offset_2053_to_mag_x_pe_26 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2053_to_mag_x_pe_26
  hls::stream<Data<int16_t>> from_img_offset_2053_to_mag_y_pe_28("from_img_offset_2053_to_mag_y_pe_28");
#pragma HLS stream variable = from_img_offset_2053_to_mag_y_pe_28 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2053_to_mag_y_pe_28
  hls::stream<Data<int16_t>> from_img_offset_2053_to_mag_y_pe_27("from_img_offset_2053_to_mag_y_pe_27");
#pragma HLS stream variable = from_img_offset_2053_to_mag_y_pe_27 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2053_to_mag_y_pe_27
  hls::stream<Data<int16_t>> from_img_offset_2053_to_mag_y_pe_26("from_img_offset_2053_to_mag_y_pe_26");
#pragma HLS stream variable = from_img_offset_2053_to_mag_y_pe_26 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2053_to_mag_y_pe_26
  hls::stream<Data<int16_t>> from_mag_x_pe_28_to_mag_x_offset_3("from_mag_x_pe_28_to_mag_x_offset_3");
#pragma HLS stream variable = from_mag_x_pe_28_to_mag_x_offset_3 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_28_to_mag_x_offset_3
  hls::stream<Data<uint16_t>> from_mag_y_pe_28_to_mag_y_offset_3("from_mag_y_pe_28_to_mag_y_offset_3");
#pragma HLS stream variable = from_mag_y_pe_28_to_mag_y_offset_3 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_28_to_mag_y_offset_3
  hls::stream<Data<int16_t>> from_mag_x_offset_3_to_mag_pe_28("from_mag_x_offset_3_to_mag_pe_28");
#pragma HLS stream variable = from_mag_x_offset_3_to_mag_pe_28 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_3_to_mag_pe_28
  hls::stream<Data<uint16_t>> from_mag_y_offset_3_to_mag_pe_28("from_mag_y_offset_3_to_mag_pe_28");
#pragma HLS stream variable = from_mag_y_offset_3_to_mag_pe_28 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_3_to_mag_pe_28
  hls::stream<Data<int16_t>> from_img_offset_2054_to_mag_x_pe_27("from_img_offset_2054_to_mag_x_pe_27");
#pragma HLS stream variable = from_img_offset_2054_to_mag_x_pe_27 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2054_to_mag_x_pe_27
  hls::stream<Data<int16_t>> from_img_offset_2054_to_mag_x_pe_25("from_img_offset_2054_to_mag_x_pe_25");
#pragma HLS stream variable = from_img_offset_2054_to_mag_x_pe_25 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2054_to_mag_x_pe_25
  hls::stream<Data<int16_t>> from_img_offset_2054_to_mag_y_pe_27("from_img_offset_2054_to_mag_y_pe_27");
#pragma HLS stream variable = from_img_offset_2054_to_mag_y_pe_27 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2054_to_mag_y_pe_27
  hls::stream<Data<int16_t>> from_img_offset_2054_to_mag_y_pe_26("from_img_offset_2054_to_mag_y_pe_26");
#pragma HLS stream variable = from_img_offset_2054_to_mag_y_pe_26 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2054_to_mag_y_pe_26
  hls::stream<Data<int16_t>> from_img_offset_2054_to_mag_y_pe_25("from_img_offset_2054_to_mag_y_pe_25");
#pragma HLS stream variable = from_img_offset_2054_to_mag_y_pe_25 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2054_to_mag_y_pe_25
  hls::stream<Data<int16_t>> from_mag_x_pe_27_to_mag_x_offset_4("from_mag_x_pe_27_to_mag_x_offset_4");
#pragma HLS stream variable = from_mag_x_pe_27_to_mag_x_offset_4 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_27_to_mag_x_offset_4
  hls::stream<Data<uint16_t>> from_mag_y_pe_27_to_mag_y_offset_4("from_mag_y_pe_27_to_mag_y_offset_4");
#pragma HLS stream variable = from_mag_y_pe_27_to_mag_y_offset_4 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_27_to_mag_y_offset_4
  hls::stream<Data<int16_t>> from_mag_x_offset_4_to_mag_pe_27("from_mag_x_offset_4_to_mag_pe_27");
#pragma HLS stream variable = from_mag_x_offset_4_to_mag_pe_27 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_4_to_mag_pe_27
  hls::stream<Data<uint16_t>> from_mag_y_offset_4_to_mag_pe_27("from_mag_y_offset_4_to_mag_pe_27");
#pragma HLS stream variable = from_mag_y_offset_4_to_mag_pe_27 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_4_to_mag_pe_27
  hls::stream<Data<int16_t>> from_img_offset_2055_to_mag_x_pe_26("from_img_offset_2055_to_mag_x_pe_26");
#pragma HLS stream variable = from_img_offset_2055_to_mag_x_pe_26 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2055_to_mag_x_pe_26
  hls::stream<Data<int16_t>> from_img_offset_2055_to_mag_x_pe_24("from_img_offset_2055_to_mag_x_pe_24");
#pragma HLS stream variable = from_img_offset_2055_to_mag_x_pe_24 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2055_to_mag_x_pe_24
  hls::stream<Data<int16_t>> from_img_offset_2055_to_mag_y_pe_26("from_img_offset_2055_to_mag_y_pe_26");
#pragma HLS stream variable = from_img_offset_2055_to_mag_y_pe_26 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2055_to_mag_y_pe_26
  hls::stream<Data<int16_t>> from_img_offset_2055_to_mag_y_pe_25("from_img_offset_2055_to_mag_y_pe_25");
#pragma HLS stream variable = from_img_offset_2055_to_mag_y_pe_25 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2055_to_mag_y_pe_25
  hls::stream<Data<int16_t>> from_img_offset_2055_to_mag_y_pe_24("from_img_offset_2055_to_mag_y_pe_24");
#pragma HLS stream variable = from_img_offset_2055_to_mag_y_pe_24 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2055_to_mag_y_pe_24
  hls::stream<Data<int16_t>> from_mag_x_pe_26_to_mag_x_offset_5("from_mag_x_pe_26_to_mag_x_offset_5");
#pragma HLS stream variable = from_mag_x_pe_26_to_mag_x_offset_5 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_26_to_mag_x_offset_5
  hls::stream<Data<uint16_t>> from_mag_y_pe_26_to_mag_y_offset_5("from_mag_y_pe_26_to_mag_y_offset_5");
#pragma HLS stream variable = from_mag_y_pe_26_to_mag_y_offset_5 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_26_to_mag_y_offset_5
  hls::stream<Data<int16_t>> from_mag_x_offset_5_to_mag_pe_26("from_mag_x_offset_5_to_mag_pe_26");
#pragma HLS stream variable = from_mag_x_offset_5_to_mag_pe_26 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_5_to_mag_pe_26
  hls::stream<Data<uint16_t>> from_mag_y_offset_5_to_mag_pe_26("from_mag_y_offset_5_to_mag_pe_26");
#pragma HLS stream variable = from_mag_y_offset_5_to_mag_pe_26 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_5_to_mag_pe_26
  hls::stream<Data<int16_t>> from_img_offset_2056_to_mag_x_pe_25("from_img_offset_2056_to_mag_x_pe_25");
#pragma HLS stream variable = from_img_offset_2056_to_mag_x_pe_25 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2056_to_mag_x_pe_25
  hls::stream<Data<int16_t>> from_img_offset_2056_to_mag_x_pe_23("from_img_offset_2056_to_mag_x_pe_23");
#pragma HLS stream variable = from_img_offset_2056_to_mag_x_pe_23 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2056_to_mag_x_pe_23
  hls::stream<Data<int16_t>> from_img_offset_2056_to_mag_y_pe_25("from_img_offset_2056_to_mag_y_pe_25");
#pragma HLS stream variable = from_img_offset_2056_to_mag_y_pe_25 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2056_to_mag_y_pe_25
  hls::stream<Data<int16_t>> from_img_offset_2056_to_mag_y_pe_24("from_img_offset_2056_to_mag_y_pe_24");
#pragma HLS stream variable = from_img_offset_2056_to_mag_y_pe_24 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2056_to_mag_y_pe_24
  hls::stream<Data<int16_t>> from_img_offset_2056_to_mag_y_pe_23("from_img_offset_2056_to_mag_y_pe_23");
#pragma HLS stream variable = from_img_offset_2056_to_mag_y_pe_23 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2056_to_mag_y_pe_23
  hls::stream<Data<int16_t>> from_mag_x_pe_25_to_mag_x_offset_6("from_mag_x_pe_25_to_mag_x_offset_6");
#pragma HLS stream variable = from_mag_x_pe_25_to_mag_x_offset_6 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_25_to_mag_x_offset_6
  hls::stream<Data<uint16_t>> from_mag_y_pe_25_to_mag_y_offset_6("from_mag_y_pe_25_to_mag_y_offset_6");
#pragma HLS stream variable = from_mag_y_pe_25_to_mag_y_offset_6 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_25_to_mag_y_offset_6
  hls::stream<Data<int16_t>> from_mag_x_offset_6_to_mag_pe_25("from_mag_x_offset_6_to_mag_pe_25");
#pragma HLS stream variable = from_mag_x_offset_6_to_mag_pe_25 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_6_to_mag_pe_25
  hls::stream<Data<uint16_t>> from_mag_y_offset_6_to_mag_pe_25("from_mag_y_offset_6_to_mag_pe_25");
#pragma HLS stream variable = from_mag_y_offset_6_to_mag_pe_25 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_6_to_mag_pe_25
  hls::stream<Data<int16_t>> from_img_offset_2057_to_mag_x_pe_24("from_img_offset_2057_to_mag_x_pe_24");
#pragma HLS stream variable = from_img_offset_2057_to_mag_x_pe_24 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2057_to_mag_x_pe_24
  hls::stream<Data<int16_t>> from_img_offset_2057_to_mag_x_pe_22("from_img_offset_2057_to_mag_x_pe_22");
#pragma HLS stream variable = from_img_offset_2057_to_mag_x_pe_22 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2057_to_mag_x_pe_22
  hls::stream<Data<int16_t>> from_img_offset_2057_to_mag_y_pe_24("from_img_offset_2057_to_mag_y_pe_24");
#pragma HLS stream variable = from_img_offset_2057_to_mag_y_pe_24 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2057_to_mag_y_pe_24
  hls::stream<Data<int16_t>> from_img_offset_2057_to_mag_y_pe_23("from_img_offset_2057_to_mag_y_pe_23");
#pragma HLS stream variable = from_img_offset_2057_to_mag_y_pe_23 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2057_to_mag_y_pe_23
  hls::stream<Data<int16_t>> from_img_offset_2057_to_mag_y_pe_22("from_img_offset_2057_to_mag_y_pe_22");
#pragma HLS stream variable = from_img_offset_2057_to_mag_y_pe_22 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2057_to_mag_y_pe_22
  hls::stream<Data<int16_t>> from_mag_x_pe_24_to_mag_x_offset_7("from_mag_x_pe_24_to_mag_x_offset_7");
#pragma HLS stream variable = from_mag_x_pe_24_to_mag_x_offset_7 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_24_to_mag_x_offset_7
  hls::stream<Data<uint16_t>> from_mag_y_pe_24_to_mag_y_offset_7("from_mag_y_pe_24_to_mag_y_offset_7");
#pragma HLS stream variable = from_mag_y_pe_24_to_mag_y_offset_7 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_24_to_mag_y_offset_7
  hls::stream<Data<int16_t>> from_mag_x_offset_7_to_mag_pe_24("from_mag_x_offset_7_to_mag_pe_24");
#pragma HLS stream variable = from_mag_x_offset_7_to_mag_pe_24 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_7_to_mag_pe_24
  hls::stream<Data<uint16_t>> from_mag_y_offset_7_to_mag_pe_24("from_mag_y_offset_7_to_mag_pe_24");
#pragma HLS stream variable = from_mag_y_offset_7_to_mag_pe_24 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_7_to_mag_pe_24
  hls::stream<Data<int16_t>> from_img_offset_2058_to_mag_x_pe_23("from_img_offset_2058_to_mag_x_pe_23");
#pragma HLS stream variable = from_img_offset_2058_to_mag_x_pe_23 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2058_to_mag_x_pe_23
  hls::stream<Data<int16_t>> from_img_offset_2058_to_mag_x_pe_21("from_img_offset_2058_to_mag_x_pe_21");
#pragma HLS stream variable = from_img_offset_2058_to_mag_x_pe_21 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2058_to_mag_x_pe_21
  hls::stream<Data<int16_t>> from_img_offset_2058_to_mag_y_pe_23("from_img_offset_2058_to_mag_y_pe_23");
#pragma HLS stream variable = from_img_offset_2058_to_mag_y_pe_23 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2058_to_mag_y_pe_23
  hls::stream<Data<int16_t>> from_img_offset_2058_to_mag_y_pe_22("from_img_offset_2058_to_mag_y_pe_22");
#pragma HLS stream variable = from_img_offset_2058_to_mag_y_pe_22 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2058_to_mag_y_pe_22
  hls::stream<Data<int16_t>> from_img_offset_2058_to_mag_y_pe_21("from_img_offset_2058_to_mag_y_pe_21");
#pragma HLS stream variable = from_img_offset_2058_to_mag_y_pe_21 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2058_to_mag_y_pe_21
  hls::stream<Data<int16_t>> from_mag_x_pe_23_to_mag_x_offset_8("from_mag_x_pe_23_to_mag_x_offset_8");
#pragma HLS stream variable = from_mag_x_pe_23_to_mag_x_offset_8 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_23_to_mag_x_offset_8
  hls::stream<Data<uint16_t>> from_mag_y_pe_23_to_mag_y_offset_8("from_mag_y_pe_23_to_mag_y_offset_8");
#pragma HLS stream variable = from_mag_y_pe_23_to_mag_y_offset_8 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_23_to_mag_y_offset_8
  hls::stream<Data<int16_t>> from_mag_x_offset_8_to_mag_pe_23("from_mag_x_offset_8_to_mag_pe_23");
#pragma HLS stream variable = from_mag_x_offset_8_to_mag_pe_23 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_8_to_mag_pe_23
  hls::stream<Data<uint16_t>> from_mag_y_offset_8_to_mag_pe_23("from_mag_y_offset_8_to_mag_pe_23");
#pragma HLS stream variable = from_mag_y_offset_8_to_mag_pe_23 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_8_to_mag_pe_23
  hls::stream<Data<int16_t>> from_img_offset_2059_to_mag_x_pe_22("from_img_offset_2059_to_mag_x_pe_22");
#pragma HLS stream variable = from_img_offset_2059_to_mag_x_pe_22 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2059_to_mag_x_pe_22
  hls::stream<Data<int16_t>> from_img_offset_2059_to_mag_x_pe_20("from_img_offset_2059_to_mag_x_pe_20");
#pragma HLS stream variable = from_img_offset_2059_to_mag_x_pe_20 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2059_to_mag_x_pe_20
  hls::stream<Data<int16_t>> from_img_offset_2059_to_mag_y_pe_22("from_img_offset_2059_to_mag_y_pe_22");
#pragma HLS stream variable = from_img_offset_2059_to_mag_y_pe_22 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2059_to_mag_y_pe_22
  hls::stream<Data<int16_t>> from_img_offset_2059_to_mag_y_pe_21("from_img_offset_2059_to_mag_y_pe_21");
#pragma HLS stream variable = from_img_offset_2059_to_mag_y_pe_21 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2059_to_mag_y_pe_21
  hls::stream<Data<int16_t>> from_img_offset_2059_to_mag_y_pe_20("from_img_offset_2059_to_mag_y_pe_20");
#pragma HLS stream variable = from_img_offset_2059_to_mag_y_pe_20 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2059_to_mag_y_pe_20
  hls::stream<Data<int16_t>> from_mag_x_pe_22_to_mag_x_offset_9("from_mag_x_pe_22_to_mag_x_offset_9");
#pragma HLS stream variable = from_mag_x_pe_22_to_mag_x_offset_9 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_22_to_mag_x_offset_9
  hls::stream<Data<uint16_t>> from_mag_y_pe_22_to_mag_y_offset_9("from_mag_y_pe_22_to_mag_y_offset_9");
#pragma HLS stream variable = from_mag_y_pe_22_to_mag_y_offset_9 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_22_to_mag_y_offset_9
  hls::stream<Data<int16_t>> from_mag_x_offset_9_to_mag_pe_22("from_mag_x_offset_9_to_mag_pe_22");
#pragma HLS stream variable = from_mag_x_offset_9_to_mag_pe_22 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_9_to_mag_pe_22
  hls::stream<Data<uint16_t>> from_mag_y_offset_9_to_mag_pe_22("from_mag_y_offset_9_to_mag_pe_22");
#pragma HLS stream variable = from_mag_y_offset_9_to_mag_pe_22 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_9_to_mag_pe_22
  hls::stream<Data<int16_t>> from_img_offset_2060_to_mag_x_pe_21("from_img_offset_2060_to_mag_x_pe_21");
#pragma HLS stream variable = from_img_offset_2060_to_mag_x_pe_21 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2060_to_mag_x_pe_21
  hls::stream<Data<int16_t>> from_img_offset_2060_to_mag_x_pe_19("from_img_offset_2060_to_mag_x_pe_19");
#pragma HLS stream variable = from_img_offset_2060_to_mag_x_pe_19 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2060_to_mag_x_pe_19
  hls::stream<Data<int16_t>> from_img_offset_2060_to_mag_y_pe_21("from_img_offset_2060_to_mag_y_pe_21");
#pragma HLS stream variable = from_img_offset_2060_to_mag_y_pe_21 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2060_to_mag_y_pe_21
  hls::stream<Data<int16_t>> from_img_offset_2060_to_mag_y_pe_20("from_img_offset_2060_to_mag_y_pe_20");
#pragma HLS stream variable = from_img_offset_2060_to_mag_y_pe_20 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2060_to_mag_y_pe_20
  hls::stream<Data<int16_t>> from_img_offset_2060_to_mag_y_pe_19("from_img_offset_2060_to_mag_y_pe_19");
#pragma HLS stream variable = from_img_offset_2060_to_mag_y_pe_19 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2060_to_mag_y_pe_19
  hls::stream<Data<int16_t>> from_mag_x_pe_21_to_mag_x_offset_10("from_mag_x_pe_21_to_mag_x_offset_10");
#pragma HLS stream variable = from_mag_x_pe_21_to_mag_x_offset_10 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_21_to_mag_x_offset_10
  hls::stream<Data<uint16_t>> from_mag_y_pe_21_to_mag_y_offset_10("from_mag_y_pe_21_to_mag_y_offset_10");
#pragma HLS stream variable = from_mag_y_pe_21_to_mag_y_offset_10 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_21_to_mag_y_offset_10
  hls::stream<Data<int16_t>> from_mag_x_offset_10_to_mag_pe_21("from_mag_x_offset_10_to_mag_pe_21");
#pragma HLS stream variable = from_mag_x_offset_10_to_mag_pe_21 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_10_to_mag_pe_21
  hls::stream<Data<uint16_t>> from_mag_y_offset_10_to_mag_pe_21("from_mag_y_offset_10_to_mag_pe_21");
#pragma HLS stream variable = from_mag_y_offset_10_to_mag_pe_21 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_10_to_mag_pe_21
  hls::stream<Data<int16_t>> from_img_offset_2061_to_mag_x_pe_20("from_img_offset_2061_to_mag_x_pe_20");
#pragma HLS stream variable = from_img_offset_2061_to_mag_x_pe_20 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2061_to_mag_x_pe_20
  hls::stream<Data<int16_t>> from_img_offset_2061_to_mag_x_pe_18("from_img_offset_2061_to_mag_x_pe_18");
#pragma HLS stream variable = from_img_offset_2061_to_mag_x_pe_18 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2061_to_mag_x_pe_18
  hls::stream<Data<int16_t>> from_img_offset_2061_to_mag_y_pe_20("from_img_offset_2061_to_mag_y_pe_20");
#pragma HLS stream variable = from_img_offset_2061_to_mag_y_pe_20 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2061_to_mag_y_pe_20
  hls::stream<Data<int16_t>> from_img_offset_2061_to_mag_y_pe_19("from_img_offset_2061_to_mag_y_pe_19");
#pragma HLS stream variable = from_img_offset_2061_to_mag_y_pe_19 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2061_to_mag_y_pe_19
  hls::stream<Data<int16_t>> from_img_offset_2061_to_mag_y_pe_18("from_img_offset_2061_to_mag_y_pe_18");
#pragma HLS stream variable = from_img_offset_2061_to_mag_y_pe_18 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2061_to_mag_y_pe_18
  hls::stream<Data<int16_t>> from_mag_x_pe_20_to_mag_x_offset_11("from_mag_x_pe_20_to_mag_x_offset_11");
#pragma HLS stream variable = from_mag_x_pe_20_to_mag_x_offset_11 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_20_to_mag_x_offset_11
  hls::stream<Data<uint16_t>> from_mag_y_pe_20_to_mag_y_offset_11("from_mag_y_pe_20_to_mag_y_offset_11");
#pragma HLS stream variable = from_mag_y_pe_20_to_mag_y_offset_11 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_20_to_mag_y_offset_11
  hls::stream<Data<int16_t>> from_mag_x_offset_11_to_mag_pe_20("from_mag_x_offset_11_to_mag_pe_20");
#pragma HLS stream variable = from_mag_x_offset_11_to_mag_pe_20 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_11_to_mag_pe_20
  hls::stream<Data<uint16_t>> from_mag_y_offset_11_to_mag_pe_20("from_mag_y_offset_11_to_mag_pe_20");
#pragma HLS stream variable = from_mag_y_offset_11_to_mag_pe_20 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_11_to_mag_pe_20
  hls::stream<Data<int16_t>> from_img_offset_2062_to_mag_x_pe_19("from_img_offset_2062_to_mag_x_pe_19");
#pragma HLS stream variable = from_img_offset_2062_to_mag_x_pe_19 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2062_to_mag_x_pe_19
  hls::stream<Data<int16_t>> from_img_offset_2062_to_mag_x_pe_17("from_img_offset_2062_to_mag_x_pe_17");
#pragma HLS stream variable = from_img_offset_2062_to_mag_x_pe_17 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2062_to_mag_x_pe_17
  hls::stream<Data<int16_t>> from_img_offset_2062_to_mag_y_pe_19("from_img_offset_2062_to_mag_y_pe_19");
#pragma HLS stream variable = from_img_offset_2062_to_mag_y_pe_19 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2062_to_mag_y_pe_19
  hls::stream<Data<int16_t>> from_img_offset_2062_to_mag_y_pe_18("from_img_offset_2062_to_mag_y_pe_18");
#pragma HLS stream variable = from_img_offset_2062_to_mag_y_pe_18 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2062_to_mag_y_pe_18
  hls::stream<Data<int16_t>> from_img_offset_2062_to_mag_y_pe_17("from_img_offset_2062_to_mag_y_pe_17");
#pragma HLS stream variable = from_img_offset_2062_to_mag_y_pe_17 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2062_to_mag_y_pe_17
  hls::stream<Data<int16_t>> from_mag_x_pe_19_to_mag_x_offset_12("from_mag_x_pe_19_to_mag_x_offset_12");
#pragma HLS stream variable = from_mag_x_pe_19_to_mag_x_offset_12 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_19_to_mag_x_offset_12
  hls::stream<Data<uint16_t>> from_mag_y_pe_19_to_mag_y_offset_12("from_mag_y_pe_19_to_mag_y_offset_12");
#pragma HLS stream variable = from_mag_y_pe_19_to_mag_y_offset_12 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_19_to_mag_y_offset_12
  hls::stream<Data<int16_t>> from_mag_x_offset_12_to_mag_pe_19("from_mag_x_offset_12_to_mag_pe_19");
#pragma HLS stream variable = from_mag_x_offset_12_to_mag_pe_19 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_12_to_mag_pe_19
  hls::stream<Data<uint16_t>> from_mag_y_offset_12_to_mag_pe_19("from_mag_y_offset_12_to_mag_pe_19");
#pragma HLS stream variable = from_mag_y_offset_12_to_mag_pe_19 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_12_to_mag_pe_19
  hls::stream<Data<int16_t>> from_img_offset_2063_to_mag_x_pe_18("from_img_offset_2063_to_mag_x_pe_18");
#pragma HLS stream variable = from_img_offset_2063_to_mag_x_pe_18 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2063_to_mag_x_pe_18
  hls::stream<Data<int16_t>> from_img_offset_2063_to_mag_x_pe_16("from_img_offset_2063_to_mag_x_pe_16");
#pragma HLS stream variable = from_img_offset_2063_to_mag_x_pe_16 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2063_to_mag_x_pe_16
  hls::stream<Data<int16_t>> from_img_offset_2063_to_mag_y_pe_18("from_img_offset_2063_to_mag_y_pe_18");
#pragma HLS stream variable = from_img_offset_2063_to_mag_y_pe_18 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2063_to_mag_y_pe_18
  hls::stream<Data<int16_t>> from_img_offset_2063_to_mag_y_pe_17("from_img_offset_2063_to_mag_y_pe_17");
#pragma HLS stream variable = from_img_offset_2063_to_mag_y_pe_17 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2063_to_mag_y_pe_17
  hls::stream<Data<int16_t>> from_img_offset_2063_to_mag_y_pe_16("from_img_offset_2063_to_mag_y_pe_16");
#pragma HLS stream variable = from_img_offset_2063_to_mag_y_pe_16 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2063_to_mag_y_pe_16
  hls::stream<Data<int16_t>> from_mag_x_pe_18_to_mag_x_offset_13("from_mag_x_pe_18_to_mag_x_offset_13");
#pragma HLS stream variable = from_mag_x_pe_18_to_mag_x_offset_13 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_18_to_mag_x_offset_13
  hls::stream<Data<uint16_t>> from_mag_y_pe_18_to_mag_y_offset_13("from_mag_y_pe_18_to_mag_y_offset_13");
#pragma HLS stream variable = from_mag_y_pe_18_to_mag_y_offset_13 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_18_to_mag_y_offset_13
  hls::stream<Data<int16_t>> from_mag_x_offset_13_to_mag_pe_18("from_mag_x_offset_13_to_mag_pe_18");
#pragma HLS stream variable = from_mag_x_offset_13_to_mag_pe_18 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_13_to_mag_pe_18
  hls::stream<Data<uint16_t>> from_mag_y_offset_13_to_mag_pe_18("from_mag_y_offset_13_to_mag_pe_18");
#pragma HLS stream variable = from_mag_y_offset_13_to_mag_pe_18 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_13_to_mag_pe_18
  hls::stream<Data<int16_t>> from_img_offset_2064_to_mag_x_pe_17("from_img_offset_2064_to_mag_x_pe_17");
#pragma HLS stream variable = from_img_offset_2064_to_mag_x_pe_17 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2064_to_mag_x_pe_17
  hls::stream<Data<int16_t>> from_img_offset_2064_to_mag_x_pe_15("from_img_offset_2064_to_mag_x_pe_15");
#pragma HLS stream variable = from_img_offset_2064_to_mag_x_pe_15 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2064_to_mag_x_pe_15
  hls::stream<Data<int16_t>> from_img_offset_2064_to_mag_y_pe_17("from_img_offset_2064_to_mag_y_pe_17");
#pragma HLS stream variable = from_img_offset_2064_to_mag_y_pe_17 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2064_to_mag_y_pe_17
  hls::stream<Data<int16_t>> from_img_offset_2064_to_mag_y_pe_16("from_img_offset_2064_to_mag_y_pe_16");
#pragma HLS stream variable = from_img_offset_2064_to_mag_y_pe_16 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2064_to_mag_y_pe_16
  hls::stream<Data<int16_t>> from_img_offset_2064_to_mag_y_pe_15("from_img_offset_2064_to_mag_y_pe_15");
#pragma HLS stream variable = from_img_offset_2064_to_mag_y_pe_15 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2064_to_mag_y_pe_15
  hls::stream<Data<int16_t>> from_mag_x_pe_17_to_mag_x_offset_14("from_mag_x_pe_17_to_mag_x_offset_14");
#pragma HLS stream variable = from_mag_x_pe_17_to_mag_x_offset_14 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_17_to_mag_x_offset_14
  hls::stream<Data<uint16_t>> from_mag_y_pe_17_to_mag_y_offset_14("from_mag_y_pe_17_to_mag_y_offset_14");
#pragma HLS stream variable = from_mag_y_pe_17_to_mag_y_offset_14 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_17_to_mag_y_offset_14
  hls::stream<Data<int16_t>> from_mag_x_offset_14_to_mag_pe_17("from_mag_x_offset_14_to_mag_pe_17");
#pragma HLS stream variable = from_mag_x_offset_14_to_mag_pe_17 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_14_to_mag_pe_17
  hls::stream<Data<uint16_t>> from_mag_y_offset_14_to_mag_pe_17("from_mag_y_offset_14_to_mag_pe_17");
#pragma HLS stream variable = from_mag_y_offset_14_to_mag_pe_17 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_14_to_mag_pe_17
  hls::stream<Data<int16_t>> from_img_offset_2065_to_mag_x_pe_16("from_img_offset_2065_to_mag_x_pe_16");
#pragma HLS stream variable = from_img_offset_2065_to_mag_x_pe_16 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2065_to_mag_x_pe_16
  hls::stream<Data<int16_t>> from_img_offset_2065_to_mag_x_pe_14("from_img_offset_2065_to_mag_x_pe_14");
#pragma HLS stream variable = from_img_offset_2065_to_mag_x_pe_14 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2065_to_mag_x_pe_14
  hls::stream<Data<int16_t>> from_img_offset_2065_to_mag_y_pe_16("from_img_offset_2065_to_mag_y_pe_16");
#pragma HLS stream variable = from_img_offset_2065_to_mag_y_pe_16 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2065_to_mag_y_pe_16
  hls::stream<Data<int16_t>> from_img_offset_2065_to_mag_y_pe_15("from_img_offset_2065_to_mag_y_pe_15");
#pragma HLS stream variable = from_img_offset_2065_to_mag_y_pe_15 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2065_to_mag_y_pe_15
  hls::stream<Data<int16_t>> from_img_offset_2065_to_mag_y_pe_14("from_img_offset_2065_to_mag_y_pe_14");
#pragma HLS stream variable = from_img_offset_2065_to_mag_y_pe_14 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2065_to_mag_y_pe_14
  hls::stream<Data<int16_t>> from_mag_x_pe_16_to_mag_x_offset_15("from_mag_x_pe_16_to_mag_x_offset_15");
#pragma HLS stream variable = from_mag_x_pe_16_to_mag_x_offset_15 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_16_to_mag_x_offset_15
  hls::stream<Data<uint16_t>> from_mag_y_pe_16_to_mag_y_offset_15("from_mag_y_pe_16_to_mag_y_offset_15");
#pragma HLS stream variable = from_mag_y_pe_16_to_mag_y_offset_15 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_16_to_mag_y_offset_15
  hls::stream<Data<int16_t>> from_mag_x_offset_15_to_mag_pe_16("from_mag_x_offset_15_to_mag_pe_16");
#pragma HLS stream variable = from_mag_x_offset_15_to_mag_pe_16 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_15_to_mag_pe_16
  hls::stream<Data<uint16_t>> from_mag_y_offset_15_to_mag_pe_16("from_mag_y_offset_15_to_mag_pe_16");
#pragma HLS stream variable = from_mag_y_offset_15_to_mag_pe_16 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_15_to_mag_pe_16
  hls::stream<Data<int16_t>> from_img_offset_2066_to_mag_x_pe_15("from_img_offset_2066_to_mag_x_pe_15");
#pragma HLS stream variable = from_img_offset_2066_to_mag_x_pe_15 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2066_to_mag_x_pe_15
  hls::stream<Data<int16_t>> from_img_offset_2066_to_mag_x_pe_13("from_img_offset_2066_to_mag_x_pe_13");
#pragma HLS stream variable = from_img_offset_2066_to_mag_x_pe_13 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2066_to_mag_x_pe_13
  hls::stream<Data<int16_t>> from_img_offset_2066_to_mag_y_pe_15("from_img_offset_2066_to_mag_y_pe_15");
#pragma HLS stream variable = from_img_offset_2066_to_mag_y_pe_15 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2066_to_mag_y_pe_15
  hls::stream<Data<int16_t>> from_img_offset_2066_to_mag_y_pe_14("from_img_offset_2066_to_mag_y_pe_14");
#pragma HLS stream variable = from_img_offset_2066_to_mag_y_pe_14 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2066_to_mag_y_pe_14
  hls::stream<Data<int16_t>> from_img_offset_2066_to_mag_y_pe_13("from_img_offset_2066_to_mag_y_pe_13");
#pragma HLS stream variable = from_img_offset_2066_to_mag_y_pe_13 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2066_to_mag_y_pe_13
  hls::stream<Data<int16_t>> from_mag_x_pe_15_to_mag_x_offset_16("from_mag_x_pe_15_to_mag_x_offset_16");
#pragma HLS stream variable = from_mag_x_pe_15_to_mag_x_offset_16 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_15_to_mag_x_offset_16
  hls::stream<Data<uint16_t>> from_mag_y_pe_15_to_mag_y_offset_16("from_mag_y_pe_15_to_mag_y_offset_16");
#pragma HLS stream variable = from_mag_y_pe_15_to_mag_y_offset_16 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_15_to_mag_y_offset_16
  hls::stream<Data<int16_t>> from_mag_x_offset_16_to_mag_pe_15("from_mag_x_offset_16_to_mag_pe_15");
#pragma HLS stream variable = from_mag_x_offset_16_to_mag_pe_15 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_16_to_mag_pe_15
  hls::stream<Data<uint16_t>> from_mag_y_offset_16_to_mag_pe_15("from_mag_y_offset_16_to_mag_pe_15");
#pragma HLS stream variable = from_mag_y_offset_16_to_mag_pe_15 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_16_to_mag_pe_15
  hls::stream<Data<int16_t>> from_img_offset_2067_to_mag_x_pe_14("from_img_offset_2067_to_mag_x_pe_14");
#pragma HLS stream variable = from_img_offset_2067_to_mag_x_pe_14 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2067_to_mag_x_pe_14
  hls::stream<Data<int16_t>> from_img_offset_2067_to_mag_x_pe_12("from_img_offset_2067_to_mag_x_pe_12");
#pragma HLS stream variable = from_img_offset_2067_to_mag_x_pe_12 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2067_to_mag_x_pe_12
  hls::stream<Data<int16_t>> from_img_offset_2067_to_mag_y_pe_14("from_img_offset_2067_to_mag_y_pe_14");
#pragma HLS stream variable = from_img_offset_2067_to_mag_y_pe_14 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2067_to_mag_y_pe_14
  hls::stream<Data<int16_t>> from_img_offset_2067_to_mag_y_pe_13("from_img_offset_2067_to_mag_y_pe_13");
#pragma HLS stream variable = from_img_offset_2067_to_mag_y_pe_13 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2067_to_mag_y_pe_13
  hls::stream<Data<int16_t>> from_img_offset_2067_to_mag_y_pe_12("from_img_offset_2067_to_mag_y_pe_12");
#pragma HLS stream variable = from_img_offset_2067_to_mag_y_pe_12 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2067_to_mag_y_pe_12
  hls::stream<Data<int16_t>> from_mag_x_pe_14_to_mag_x_offset_17("from_mag_x_pe_14_to_mag_x_offset_17");
#pragma HLS stream variable = from_mag_x_pe_14_to_mag_x_offset_17 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_14_to_mag_x_offset_17
  hls::stream<Data<uint16_t>> from_mag_y_pe_14_to_mag_y_offset_17("from_mag_y_pe_14_to_mag_y_offset_17");
#pragma HLS stream variable = from_mag_y_pe_14_to_mag_y_offset_17 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_14_to_mag_y_offset_17
  hls::stream<Data<int16_t>> from_mag_x_offset_17_to_mag_pe_14("from_mag_x_offset_17_to_mag_pe_14");
#pragma HLS stream variable = from_mag_x_offset_17_to_mag_pe_14 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_17_to_mag_pe_14
  hls::stream<Data<uint16_t>> from_mag_y_offset_17_to_mag_pe_14("from_mag_y_offset_17_to_mag_pe_14");
#pragma HLS stream variable = from_mag_y_offset_17_to_mag_pe_14 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_17_to_mag_pe_14
  hls::stream<Data<int16_t>> from_img_offset_2068_to_mag_x_pe_13("from_img_offset_2068_to_mag_x_pe_13");
#pragma HLS stream variable = from_img_offset_2068_to_mag_x_pe_13 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2068_to_mag_x_pe_13
  hls::stream<Data<int16_t>> from_img_offset_2068_to_mag_x_pe_11("from_img_offset_2068_to_mag_x_pe_11");
#pragma HLS stream variable = from_img_offset_2068_to_mag_x_pe_11 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2068_to_mag_x_pe_11
  hls::stream<Data<int16_t>> from_img_offset_2068_to_mag_y_pe_13("from_img_offset_2068_to_mag_y_pe_13");
#pragma HLS stream variable = from_img_offset_2068_to_mag_y_pe_13 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2068_to_mag_y_pe_13
  hls::stream<Data<int16_t>> from_img_offset_2068_to_mag_y_pe_12("from_img_offset_2068_to_mag_y_pe_12");
#pragma HLS stream variable = from_img_offset_2068_to_mag_y_pe_12 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2068_to_mag_y_pe_12
  hls::stream<Data<int16_t>> from_img_offset_2068_to_mag_y_pe_11("from_img_offset_2068_to_mag_y_pe_11");
#pragma HLS stream variable = from_img_offset_2068_to_mag_y_pe_11 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2068_to_mag_y_pe_11
  hls::stream<Data<int16_t>> from_mag_x_pe_13_to_mag_x_offset_18("from_mag_x_pe_13_to_mag_x_offset_18");
#pragma HLS stream variable = from_mag_x_pe_13_to_mag_x_offset_18 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_13_to_mag_x_offset_18
  hls::stream<Data<uint16_t>> from_mag_y_pe_13_to_mag_y_offset_18("from_mag_y_pe_13_to_mag_y_offset_18");
#pragma HLS stream variable = from_mag_y_pe_13_to_mag_y_offset_18 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_13_to_mag_y_offset_18
  hls::stream<Data<int16_t>> from_mag_x_offset_18_to_mag_pe_13("from_mag_x_offset_18_to_mag_pe_13");
#pragma HLS stream variable = from_mag_x_offset_18_to_mag_pe_13 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_18_to_mag_pe_13
  hls::stream<Data<uint16_t>> from_mag_y_offset_18_to_mag_pe_13("from_mag_y_offset_18_to_mag_pe_13");
#pragma HLS stream variable = from_mag_y_offset_18_to_mag_pe_13 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_18_to_mag_pe_13
  hls::stream<Data<int16_t>> from_img_offset_2069_to_mag_x_pe_12("from_img_offset_2069_to_mag_x_pe_12");
#pragma HLS stream variable = from_img_offset_2069_to_mag_x_pe_12 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2069_to_mag_x_pe_12
  hls::stream<Data<int16_t>> from_img_offset_2069_to_mag_x_pe_10("from_img_offset_2069_to_mag_x_pe_10");
#pragma HLS stream variable = from_img_offset_2069_to_mag_x_pe_10 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2069_to_mag_x_pe_10
  hls::stream<Data<int16_t>> from_img_offset_2069_to_mag_y_pe_12("from_img_offset_2069_to_mag_y_pe_12");
#pragma HLS stream variable = from_img_offset_2069_to_mag_y_pe_12 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2069_to_mag_y_pe_12
  hls::stream<Data<int16_t>> from_img_offset_2069_to_mag_y_pe_11("from_img_offset_2069_to_mag_y_pe_11");
#pragma HLS stream variable = from_img_offset_2069_to_mag_y_pe_11 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2069_to_mag_y_pe_11
  hls::stream<Data<int16_t>> from_img_offset_2069_to_mag_y_pe_10("from_img_offset_2069_to_mag_y_pe_10");
#pragma HLS stream variable = from_img_offset_2069_to_mag_y_pe_10 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2069_to_mag_y_pe_10
  hls::stream<Data<int16_t>> from_mag_x_pe_12_to_mag_x_offset_19("from_mag_x_pe_12_to_mag_x_offset_19");
#pragma HLS stream variable = from_mag_x_pe_12_to_mag_x_offset_19 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_12_to_mag_x_offset_19
  hls::stream<Data<uint16_t>> from_mag_y_pe_12_to_mag_y_offset_19("from_mag_y_pe_12_to_mag_y_offset_19");
#pragma HLS stream variable = from_mag_y_pe_12_to_mag_y_offset_19 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_12_to_mag_y_offset_19
  hls::stream<Data<int16_t>> from_mag_x_offset_19_to_mag_pe_12("from_mag_x_offset_19_to_mag_pe_12");
#pragma HLS stream variable = from_mag_x_offset_19_to_mag_pe_12 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_19_to_mag_pe_12
  hls::stream<Data<uint16_t>> from_mag_y_offset_19_to_mag_pe_12("from_mag_y_offset_19_to_mag_pe_12");
#pragma HLS stream variable = from_mag_y_offset_19_to_mag_pe_12 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_19_to_mag_pe_12
  hls::stream<Data<int16_t>> from_img_offset_2070_to_mag_x_pe_11("from_img_offset_2070_to_mag_x_pe_11");
#pragma HLS stream variable = from_img_offset_2070_to_mag_x_pe_11 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2070_to_mag_x_pe_11
  hls::stream<Data<int16_t>> from_img_offset_2070_to_mag_x_pe_9("from_img_offset_2070_to_mag_x_pe_9");
#pragma HLS stream variable = from_img_offset_2070_to_mag_x_pe_9 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2070_to_mag_x_pe_9
  hls::stream<Data<int16_t>> from_img_offset_2070_to_mag_y_pe_11("from_img_offset_2070_to_mag_y_pe_11");
#pragma HLS stream variable = from_img_offset_2070_to_mag_y_pe_11 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2070_to_mag_y_pe_11
  hls::stream<Data<int16_t>> from_img_offset_2070_to_mag_y_pe_10("from_img_offset_2070_to_mag_y_pe_10");
#pragma HLS stream variable = from_img_offset_2070_to_mag_y_pe_10 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2070_to_mag_y_pe_10
  hls::stream<Data<int16_t>> from_img_offset_2070_to_mag_y_pe_9("from_img_offset_2070_to_mag_y_pe_9");
#pragma HLS stream variable = from_img_offset_2070_to_mag_y_pe_9 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2070_to_mag_y_pe_9
  hls::stream<Data<int16_t>> from_mag_x_pe_11_to_mag_x_offset_20("from_mag_x_pe_11_to_mag_x_offset_20");
#pragma HLS stream variable = from_mag_x_pe_11_to_mag_x_offset_20 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_11_to_mag_x_offset_20
  hls::stream<Data<uint16_t>> from_mag_y_pe_11_to_mag_y_offset_20("from_mag_y_pe_11_to_mag_y_offset_20");
#pragma HLS stream variable = from_mag_y_pe_11_to_mag_y_offset_20 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_11_to_mag_y_offset_20
  hls::stream<Data<int16_t>> from_mag_x_offset_20_to_mag_pe_11("from_mag_x_offset_20_to_mag_pe_11");
#pragma HLS stream variable = from_mag_x_offset_20_to_mag_pe_11 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_20_to_mag_pe_11
  hls::stream<Data<uint16_t>> from_mag_y_offset_20_to_mag_pe_11("from_mag_y_offset_20_to_mag_pe_11");
#pragma HLS stream variable = from_mag_y_offset_20_to_mag_pe_11 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_20_to_mag_pe_11
  hls::stream<Data<int16_t>> from_img_offset_2071_to_mag_x_pe_10("from_img_offset_2071_to_mag_x_pe_10");
#pragma HLS stream variable = from_img_offset_2071_to_mag_x_pe_10 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2071_to_mag_x_pe_10
  hls::stream<Data<int16_t>> from_img_offset_2071_to_mag_x_pe_8("from_img_offset_2071_to_mag_x_pe_8");
#pragma HLS stream variable = from_img_offset_2071_to_mag_x_pe_8 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2071_to_mag_x_pe_8
  hls::stream<Data<int16_t>> from_img_offset_2071_to_mag_y_pe_10("from_img_offset_2071_to_mag_y_pe_10");
#pragma HLS stream variable = from_img_offset_2071_to_mag_y_pe_10 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2071_to_mag_y_pe_10
  hls::stream<Data<int16_t>> from_img_offset_2071_to_mag_y_pe_9("from_img_offset_2071_to_mag_y_pe_9");
#pragma HLS stream variable = from_img_offset_2071_to_mag_y_pe_9 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2071_to_mag_y_pe_9
  hls::stream<Data<int16_t>> from_img_offset_2071_to_mag_y_pe_8("from_img_offset_2071_to_mag_y_pe_8");
#pragma HLS stream variable = from_img_offset_2071_to_mag_y_pe_8 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2071_to_mag_y_pe_8
  hls::stream<Data<int16_t>> from_mag_x_pe_10_to_mag_x_offset_21("from_mag_x_pe_10_to_mag_x_offset_21");
#pragma HLS stream variable = from_mag_x_pe_10_to_mag_x_offset_21 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_10_to_mag_x_offset_21
  hls::stream<Data<uint16_t>> from_mag_y_pe_10_to_mag_y_offset_21("from_mag_y_pe_10_to_mag_y_offset_21");
#pragma HLS stream variable = from_mag_y_pe_10_to_mag_y_offset_21 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_10_to_mag_y_offset_21
  hls::stream<Data<int16_t>> from_mag_x_offset_21_to_mag_pe_10("from_mag_x_offset_21_to_mag_pe_10");
#pragma HLS stream variable = from_mag_x_offset_21_to_mag_pe_10 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_21_to_mag_pe_10
  hls::stream<Data<uint16_t>> from_mag_y_offset_21_to_mag_pe_10("from_mag_y_offset_21_to_mag_pe_10");
#pragma HLS stream variable = from_mag_y_offset_21_to_mag_pe_10 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_21_to_mag_pe_10
  hls::stream<Data<int16_t>> from_img_offset_2072_to_mag_x_pe_9("from_img_offset_2072_to_mag_x_pe_9");
#pragma HLS stream variable = from_img_offset_2072_to_mag_x_pe_9 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2072_to_mag_x_pe_9
  hls::stream<Data<int16_t>> from_img_offset_2072_to_mag_x_pe_7("from_img_offset_2072_to_mag_x_pe_7");
#pragma HLS stream variable = from_img_offset_2072_to_mag_x_pe_7 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2072_to_mag_x_pe_7
  hls::stream<Data<int16_t>> from_img_offset_2072_to_mag_y_pe_9("from_img_offset_2072_to_mag_y_pe_9");
#pragma HLS stream variable = from_img_offset_2072_to_mag_y_pe_9 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2072_to_mag_y_pe_9
  hls::stream<Data<int16_t>> from_img_offset_2072_to_mag_y_pe_8("from_img_offset_2072_to_mag_y_pe_8");
#pragma HLS stream variable = from_img_offset_2072_to_mag_y_pe_8 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2072_to_mag_y_pe_8
  hls::stream<Data<int16_t>> from_img_offset_2072_to_mag_y_pe_7("from_img_offset_2072_to_mag_y_pe_7");
#pragma HLS stream variable = from_img_offset_2072_to_mag_y_pe_7 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2072_to_mag_y_pe_7
  hls::stream<Data<int16_t>> from_mag_x_pe_9_to_mag_x_offset_22("from_mag_x_pe_9_to_mag_x_offset_22");
#pragma HLS stream variable = from_mag_x_pe_9_to_mag_x_offset_22 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_9_to_mag_x_offset_22
  hls::stream<Data<uint16_t>> from_mag_y_pe_9_to_mag_y_offset_22("from_mag_y_pe_9_to_mag_y_offset_22");
#pragma HLS stream variable = from_mag_y_pe_9_to_mag_y_offset_22 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_9_to_mag_y_offset_22
  hls::stream<Data<int16_t>> from_mag_x_offset_22_to_mag_pe_9("from_mag_x_offset_22_to_mag_pe_9");
#pragma HLS stream variable = from_mag_x_offset_22_to_mag_pe_9 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_22_to_mag_pe_9
  hls::stream<Data<uint16_t>> from_mag_y_offset_22_to_mag_pe_9("from_mag_y_offset_22_to_mag_pe_9");
#pragma HLS stream variable = from_mag_y_offset_22_to_mag_pe_9 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_22_to_mag_pe_9
  hls::stream<Data<int16_t>> from_img_offset_2073_to_mag_x_pe_8("from_img_offset_2073_to_mag_x_pe_8");
#pragma HLS stream variable = from_img_offset_2073_to_mag_x_pe_8 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2073_to_mag_x_pe_8
  hls::stream<Data<int16_t>> from_img_offset_2073_to_mag_x_pe_6("from_img_offset_2073_to_mag_x_pe_6");
#pragma HLS stream variable = from_img_offset_2073_to_mag_x_pe_6 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2073_to_mag_x_pe_6
  hls::stream<Data<int16_t>> from_img_offset_2073_to_mag_y_pe_8("from_img_offset_2073_to_mag_y_pe_8");
#pragma HLS stream variable = from_img_offset_2073_to_mag_y_pe_8 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2073_to_mag_y_pe_8
  hls::stream<Data<int16_t>> from_img_offset_2073_to_mag_y_pe_7("from_img_offset_2073_to_mag_y_pe_7");
#pragma HLS stream variable = from_img_offset_2073_to_mag_y_pe_7 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2073_to_mag_y_pe_7
  hls::stream<Data<int16_t>> from_img_offset_2073_to_mag_y_pe_6("from_img_offset_2073_to_mag_y_pe_6");
#pragma HLS stream variable = from_img_offset_2073_to_mag_y_pe_6 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2073_to_mag_y_pe_6
  hls::stream<Data<int16_t>> from_mag_x_pe_8_to_mag_x_offset_23("from_mag_x_pe_8_to_mag_x_offset_23");
#pragma HLS stream variable = from_mag_x_pe_8_to_mag_x_offset_23 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_8_to_mag_x_offset_23
  hls::stream<Data<uint16_t>> from_mag_y_pe_8_to_mag_y_offset_23("from_mag_y_pe_8_to_mag_y_offset_23");
#pragma HLS stream variable = from_mag_y_pe_8_to_mag_y_offset_23 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_8_to_mag_y_offset_23
  hls::stream<Data<int16_t>> from_mag_x_offset_23_to_mag_pe_8("from_mag_x_offset_23_to_mag_pe_8");
#pragma HLS stream variable = from_mag_x_offset_23_to_mag_pe_8 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_23_to_mag_pe_8
  hls::stream<Data<uint16_t>> from_mag_y_offset_23_to_mag_pe_8("from_mag_y_offset_23_to_mag_pe_8");
#pragma HLS stream variable = from_mag_y_offset_23_to_mag_pe_8 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_23_to_mag_pe_8
  hls::stream<Data<int16_t>> from_img_offset_2074_to_mag_x_pe_7("from_img_offset_2074_to_mag_x_pe_7");
#pragma HLS stream variable = from_img_offset_2074_to_mag_x_pe_7 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2074_to_mag_x_pe_7
  hls::stream<Data<int16_t>> from_img_offset_2074_to_mag_x_pe_5("from_img_offset_2074_to_mag_x_pe_5");
#pragma HLS stream variable = from_img_offset_2074_to_mag_x_pe_5 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2074_to_mag_x_pe_5
  hls::stream<Data<int16_t>> from_img_offset_2074_to_mag_y_pe_7("from_img_offset_2074_to_mag_y_pe_7");
#pragma HLS stream variable = from_img_offset_2074_to_mag_y_pe_7 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2074_to_mag_y_pe_7
  hls::stream<Data<int16_t>> from_img_offset_2074_to_mag_y_pe_6("from_img_offset_2074_to_mag_y_pe_6");
#pragma HLS stream variable = from_img_offset_2074_to_mag_y_pe_6 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2074_to_mag_y_pe_6
  hls::stream<Data<int16_t>> from_img_offset_2074_to_mag_y_pe_5("from_img_offset_2074_to_mag_y_pe_5");
#pragma HLS stream variable = from_img_offset_2074_to_mag_y_pe_5 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2074_to_mag_y_pe_5
  hls::stream<Data<int16_t>> from_mag_x_pe_7_to_mag_x_offset_24("from_mag_x_pe_7_to_mag_x_offset_24");
#pragma HLS stream variable = from_mag_x_pe_7_to_mag_x_offset_24 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_7_to_mag_x_offset_24
  hls::stream<Data<uint16_t>> from_mag_y_pe_7_to_mag_y_offset_24("from_mag_y_pe_7_to_mag_y_offset_24");
#pragma HLS stream variable = from_mag_y_pe_7_to_mag_y_offset_24 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_7_to_mag_y_offset_24
  hls::stream<Data<int16_t>> from_mag_x_offset_24_to_mag_pe_7("from_mag_x_offset_24_to_mag_pe_7");
#pragma HLS stream variable = from_mag_x_offset_24_to_mag_pe_7 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_24_to_mag_pe_7
  hls::stream<Data<uint16_t>> from_mag_y_offset_24_to_mag_pe_7("from_mag_y_offset_24_to_mag_pe_7");
#pragma HLS stream variable = from_mag_y_offset_24_to_mag_pe_7 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_24_to_mag_pe_7
  hls::stream<Data<int16_t>> from_img_offset_2075_to_mag_x_pe_6("from_img_offset_2075_to_mag_x_pe_6");
#pragma HLS stream variable = from_img_offset_2075_to_mag_x_pe_6 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2075_to_mag_x_pe_6
  hls::stream<Data<int16_t>> from_img_offset_2075_to_mag_x_pe_4("from_img_offset_2075_to_mag_x_pe_4");
#pragma HLS stream variable = from_img_offset_2075_to_mag_x_pe_4 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2075_to_mag_x_pe_4
  hls::stream<Data<int16_t>> from_img_offset_2075_to_mag_y_pe_6("from_img_offset_2075_to_mag_y_pe_6");
#pragma HLS stream variable = from_img_offset_2075_to_mag_y_pe_6 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2075_to_mag_y_pe_6
  hls::stream<Data<int16_t>> from_img_offset_2075_to_mag_y_pe_5("from_img_offset_2075_to_mag_y_pe_5");
#pragma HLS stream variable = from_img_offset_2075_to_mag_y_pe_5 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2075_to_mag_y_pe_5
  hls::stream<Data<int16_t>> from_img_offset_2075_to_mag_y_pe_4("from_img_offset_2075_to_mag_y_pe_4");
#pragma HLS stream variable = from_img_offset_2075_to_mag_y_pe_4 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2075_to_mag_y_pe_4
  hls::stream<Data<int16_t>> from_mag_x_pe_6_to_mag_x_offset_25("from_mag_x_pe_6_to_mag_x_offset_25");
#pragma HLS stream variable = from_mag_x_pe_6_to_mag_x_offset_25 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_6_to_mag_x_offset_25
  hls::stream<Data<uint16_t>> from_mag_y_pe_6_to_mag_y_offset_25("from_mag_y_pe_6_to_mag_y_offset_25");
#pragma HLS stream variable = from_mag_y_pe_6_to_mag_y_offset_25 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_6_to_mag_y_offset_25
  hls::stream<Data<int16_t>> from_mag_x_offset_25_to_mag_pe_6("from_mag_x_offset_25_to_mag_pe_6");
#pragma HLS stream variable = from_mag_x_offset_25_to_mag_pe_6 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_25_to_mag_pe_6
  hls::stream<Data<uint16_t>> from_mag_y_offset_25_to_mag_pe_6("from_mag_y_offset_25_to_mag_pe_6");
#pragma HLS stream variable = from_mag_y_offset_25_to_mag_pe_6 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_25_to_mag_pe_6
  hls::stream<Data<int16_t>> from_img_offset_2076_to_mag_x_pe_5("from_img_offset_2076_to_mag_x_pe_5");
#pragma HLS stream variable = from_img_offset_2076_to_mag_x_pe_5 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2076_to_mag_x_pe_5
  hls::stream<Data<int16_t>> from_img_offset_2076_to_mag_x_pe_3("from_img_offset_2076_to_mag_x_pe_3");
#pragma HLS stream variable = from_img_offset_2076_to_mag_x_pe_3 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2076_to_mag_x_pe_3
  hls::stream<Data<int16_t>> from_img_offset_2076_to_mag_y_pe_5("from_img_offset_2076_to_mag_y_pe_5");
#pragma HLS stream variable = from_img_offset_2076_to_mag_y_pe_5 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2076_to_mag_y_pe_5
  hls::stream<Data<int16_t>> from_img_offset_2076_to_mag_y_pe_4("from_img_offset_2076_to_mag_y_pe_4");
#pragma HLS stream variable = from_img_offset_2076_to_mag_y_pe_4 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2076_to_mag_y_pe_4
  hls::stream<Data<int16_t>> from_img_offset_2076_to_mag_y_pe_3("from_img_offset_2076_to_mag_y_pe_3");
#pragma HLS stream variable = from_img_offset_2076_to_mag_y_pe_3 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2076_to_mag_y_pe_3
  hls::stream<Data<int16_t>> from_mag_x_pe_5_to_mag_x_offset_26("from_mag_x_pe_5_to_mag_x_offset_26");
#pragma HLS stream variable = from_mag_x_pe_5_to_mag_x_offset_26 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_5_to_mag_x_offset_26
  hls::stream<Data<uint16_t>> from_mag_y_pe_5_to_mag_y_offset_26("from_mag_y_pe_5_to_mag_y_offset_26");
#pragma HLS stream variable = from_mag_y_pe_5_to_mag_y_offset_26 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_5_to_mag_y_offset_26
  hls::stream<Data<int16_t>> from_mag_x_offset_26_to_mag_pe_5("from_mag_x_offset_26_to_mag_pe_5");
#pragma HLS stream variable = from_mag_x_offset_26_to_mag_pe_5 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_26_to_mag_pe_5
  hls::stream<Data<uint16_t>> from_mag_y_offset_26_to_mag_pe_5("from_mag_y_offset_26_to_mag_pe_5");
#pragma HLS stream variable = from_mag_y_offset_26_to_mag_pe_5 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_26_to_mag_pe_5
  hls::stream<Data<int16_t>> from_img_offset_2077_to_mag_x_pe_4("from_img_offset_2077_to_mag_x_pe_4");
#pragma HLS stream variable = from_img_offset_2077_to_mag_x_pe_4 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2077_to_mag_x_pe_4
  hls::stream<Data<int16_t>> from_img_offset_2077_to_mag_x_pe_2("from_img_offset_2077_to_mag_x_pe_2");
#pragma HLS stream variable = from_img_offset_2077_to_mag_x_pe_2 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2077_to_mag_x_pe_2
  hls::stream<Data<int16_t>> from_img_offset_2077_to_mag_y_pe_4("from_img_offset_2077_to_mag_y_pe_4");
#pragma HLS stream variable = from_img_offset_2077_to_mag_y_pe_4 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2077_to_mag_y_pe_4
  hls::stream<Data<int16_t>> from_img_offset_2077_to_mag_y_pe_3("from_img_offset_2077_to_mag_y_pe_3");
#pragma HLS stream variable = from_img_offset_2077_to_mag_y_pe_3 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2077_to_mag_y_pe_3
  hls::stream<Data<int16_t>> from_img_offset_2077_to_mag_y_pe_2("from_img_offset_2077_to_mag_y_pe_2");
#pragma HLS stream variable = from_img_offset_2077_to_mag_y_pe_2 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2077_to_mag_y_pe_2
  hls::stream<Data<int16_t>> from_mag_x_pe_4_to_mag_x_offset_27("from_mag_x_pe_4_to_mag_x_offset_27");
#pragma HLS stream variable = from_mag_x_pe_4_to_mag_x_offset_27 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_4_to_mag_x_offset_27
  hls::stream<Data<uint16_t>> from_mag_y_pe_4_to_mag_y_offset_27("from_mag_y_pe_4_to_mag_y_offset_27");
#pragma HLS stream variable = from_mag_y_pe_4_to_mag_y_offset_27 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_4_to_mag_y_offset_27
  hls::stream<Data<int16_t>> from_mag_x_offset_27_to_mag_pe_4("from_mag_x_offset_27_to_mag_pe_4");
#pragma HLS stream variable = from_mag_x_offset_27_to_mag_pe_4 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_27_to_mag_pe_4
  hls::stream<Data<uint16_t>> from_mag_y_offset_27_to_mag_pe_4("from_mag_y_offset_27_to_mag_pe_4");
#pragma HLS stream variable = from_mag_y_offset_27_to_mag_pe_4 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_27_to_mag_pe_4
  hls::stream<Data<int16_t>> from_img_offset_2078_to_mag_x_pe_3("from_img_offset_2078_to_mag_x_pe_3");
#pragma HLS stream variable = from_img_offset_2078_to_mag_x_pe_3 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2078_to_mag_x_pe_3
  hls::stream<Data<int16_t>> from_img_offset_2078_to_mag_x_pe_1("from_img_offset_2078_to_mag_x_pe_1");
#pragma HLS stream variable = from_img_offset_2078_to_mag_x_pe_1 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_2078_to_mag_x_pe_1
  hls::stream<Data<int16_t>> from_img_offset_2078_to_mag_y_pe_3("from_img_offset_2078_to_mag_y_pe_3");
#pragma HLS stream variable = from_img_offset_2078_to_mag_y_pe_3 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2078_to_mag_y_pe_3
  hls::stream<Data<int16_t>> from_img_offset_2078_to_mag_y_pe_2("from_img_offset_2078_to_mag_y_pe_2");
#pragma HLS stream variable = from_img_offset_2078_to_mag_y_pe_2 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2078_to_mag_y_pe_2
  hls::stream<Data<int16_t>> from_img_offset_2078_to_mag_y_pe_1("from_img_offset_2078_to_mag_y_pe_1");
#pragma HLS stream variable = from_img_offset_2078_to_mag_y_pe_1 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_2078_to_mag_y_pe_1
  hls::stream<Data<int16_t>> from_mag_x_pe_3_to_mag_x_offset_28("from_mag_x_pe_3_to_mag_x_offset_28");
#pragma HLS stream variable = from_mag_x_pe_3_to_mag_x_offset_28 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_3_to_mag_x_offset_28
  hls::stream<Data<uint16_t>> from_mag_y_pe_3_to_mag_y_offset_28("from_mag_y_pe_3_to_mag_y_offset_28");
#pragma HLS stream variable = from_mag_y_pe_3_to_mag_y_offset_28 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_3_to_mag_y_offset_28
  hls::stream<Data<int16_t>> from_mag_x_offset_28_to_mag_pe_3("from_mag_x_offset_28_to_mag_pe_3");
#pragma HLS stream variable = from_mag_x_offset_28_to_mag_pe_3 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_28_to_mag_pe_3
  hls::stream<Data<uint16_t>> from_mag_y_offset_28_to_mag_pe_3("from_mag_y_offset_28_to_mag_pe_3");
#pragma HLS stream variable = from_mag_y_offset_28_to_mag_pe_3 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_28_to_mag_pe_3
  hls::stream<Data<int16_t>> from_img_offset_2079_to_mag_x_pe_2("from_img_offset_2079_to_mag_x_pe_2");
#pragma HLS stream variable = from_img_offset_2079_to_mag_x_pe_2 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2079_to_mag_x_pe_2
  hls::stream<Data<int16_t>> from_img_offset_2079_to_mag_x_pe_0("from_img_offset_2079_to_mag_x_pe_0");
#pragma HLS stream variable = from_img_offset_2079_to_mag_x_pe_0 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_2079_to_mag_x_pe_0
  hls::stream<Data<int16_t>> from_img_offset_2079_to_mag_y_pe_2("from_img_offset_2079_to_mag_y_pe_2");
#pragma HLS stream variable = from_img_offset_2079_to_mag_y_pe_2 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2079_to_mag_y_pe_2
  hls::stream<Data<int16_t>> from_img_offset_2079_to_mag_y_pe_1("from_img_offset_2079_to_mag_y_pe_1");
#pragma HLS stream variable = from_img_offset_2079_to_mag_y_pe_1 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_2079_to_mag_y_pe_1
  hls::stream<Data<int16_t>> from_img_offset_2079_to_mag_y_pe_0("from_img_offset_2079_to_mag_y_pe_0");
#pragma HLS stream variable = from_img_offset_2079_to_mag_y_pe_0 depth = 5
#pragma HLS aggregate bit variable = from_img_offset_2079_to_mag_y_pe_0
  hls::stream<Data<int16_t>> from_mag_x_pe_2_to_mag_x_offset_29("from_mag_x_pe_2_to_mag_x_offset_29");
#pragma HLS stream variable = from_mag_x_pe_2_to_mag_x_offset_29 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_2_to_mag_x_offset_29
  hls::stream<Data<uint16_t>> from_mag_y_pe_2_to_mag_y_offset_29("from_mag_y_pe_2_to_mag_y_offset_29");
#pragma HLS stream variable = from_mag_y_pe_2_to_mag_y_offset_29 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_2_to_mag_y_offset_29
  hls::stream<Data<int16_t>> from_mag_x_offset_29_to_mag_pe_2("from_mag_x_offset_29_to_mag_pe_2");
#pragma HLS stream variable = from_mag_x_offset_29_to_mag_pe_2 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_29_to_mag_pe_2
  hls::stream<Data<uint16_t>> from_mag_y_offset_29_to_mag_pe_2("from_mag_y_offset_29_to_mag_pe_2");
#pragma HLS stream variable = from_mag_y_offset_29_to_mag_pe_2 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_29_to_mag_pe_2
  hls::stream<Data<uint16_t>> from_mag_pe_29_to_mag_bank_1("from_mag_pe_29_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_29_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_29_to_mag_bank_1
  hls::stream<Data<int16_t>> from_img_offset_1056_to_img_offset_2048("from_img_offset_1056_to_img_offset_2048");
#pragma HLS stream variable = from_img_offset_1056_to_img_offset_2048 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1056_to_img_offset_2048
  hls::stream<Data<int16_t>> from_img_offset_1056_to_mag_x_pe_1("from_img_offset_1056_to_mag_x_pe_1");
#pragma HLS stream variable = from_img_offset_1056_to_mag_x_pe_1 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_1056_to_mag_x_pe_1
  hls::stream<Data<uint16_t>> from_mag_pe_28_to_mag_bank_1("from_mag_pe_28_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_28_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_28_to_mag_bank_1
  hls::stream<Data<int16_t>> from_img_offset_1057_to_img_offset_2049("from_img_offset_1057_to_img_offset_2049");
#pragma HLS stream variable = from_img_offset_1057_to_img_offset_2049 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_1057_to_img_offset_2049
  hls::stream<Data<int16_t>> from_img_offset_1057_to_mag_x_pe_0("from_img_offset_1057_to_mag_x_pe_0");
#pragma HLS stream variable = from_img_offset_1057_to_mag_x_pe_0 depth = 7
#pragma HLS aggregate bit variable = from_img_offset_1057_to_mag_x_pe_0
  hls::stream<Data<uint16_t>> from_mag_pe_27_to_mag_bank_1("from_mag_pe_27_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_27_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_27_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_26_to_mag_bank_1("from_mag_pe_26_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_26_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_26_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_25_to_mag_bank_1("from_mag_pe_25_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_25_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_25_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_24_to_mag_bank_1("from_mag_pe_24_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_24_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_24_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_23_to_mag_bank_1("from_mag_pe_23_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_23_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_23_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_22_to_mag_bank_1("from_mag_pe_22_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_22_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_22_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_21_to_mag_bank_1("from_mag_pe_21_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_21_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_21_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_20_to_mag_bank_1("from_mag_pe_20_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_20_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_20_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_19_to_mag_bank_1("from_mag_pe_19_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_19_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_19_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_18_to_mag_bank_1("from_mag_pe_18_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_18_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_18_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_17_to_mag_bank_1("from_mag_pe_17_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_17_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_17_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_16_to_mag_bank_1("from_mag_pe_16_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_16_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_16_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_15_to_mag_bank_1("from_mag_pe_15_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_15_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_15_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_14_to_mag_bank_1("from_mag_pe_14_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_14_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_14_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_13_to_mag_bank_1("from_mag_pe_13_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_13_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_13_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_12_to_mag_bank_1("from_mag_pe_12_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_12_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_12_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_11_to_mag_bank_1("from_mag_pe_11_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_11_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_11_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_10_to_mag_bank_1("from_mag_pe_10_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_10_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_10_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_9_to_mag_bank_1("from_mag_pe_9_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_9_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_9_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_8_to_mag_bank_1("from_mag_pe_8_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_8_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_8_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_7_to_mag_bank_1("from_mag_pe_7_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_7_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_7_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_6_to_mag_bank_1("from_mag_pe_6_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_6_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_6_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_5_to_mag_bank_1("from_mag_pe_5_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_5_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_5_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_4_to_mag_bank_1("from_mag_pe_4_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_4_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_4_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_3_to_mag_bank_1("from_mag_pe_3_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_3_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_3_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_2_to_mag_bank_1("from_mag_pe_2_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_2_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_2_to_mag_bank_1
  hls::stream<Data<int16_t>> from_img_offset_2048_to_img_offset_2080("from_img_offset_2048_to_img_offset_2080");
#pragma HLS stream variable = from_img_offset_2048_to_img_offset_2080 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2048_to_img_offset_2080
  hls::stream<Data<int16_t>> from_img_offset_2048_to_mag_x_pe_31("from_img_offset_2048_to_mag_x_pe_31");
#pragma HLS stream variable = from_img_offset_2048_to_mag_x_pe_31 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2048_to_mag_x_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2048_to_mag_y_pe_31("from_img_offset_2048_to_mag_y_pe_31");
#pragma HLS stream variable = from_img_offset_2048_to_mag_y_pe_31 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2048_to_mag_y_pe_31
  hls::stream<Data<int16_t>> from_mag_x_pe_31_to_mag_x_offset_0("from_mag_x_pe_31_to_mag_x_offset_0");
#pragma HLS stream variable = from_mag_x_pe_31_to_mag_x_offset_0 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_31_to_mag_x_offset_0
  hls::stream<Data<int16_t>> from_mag_x_offset_0_to_mag_pe_31("from_mag_x_offset_0_to_mag_pe_31");
#pragma HLS stream variable = from_mag_x_offset_0_to_mag_pe_31 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_0_to_mag_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2049_to_img_offset_2081("from_img_offset_2049_to_img_offset_2081");
#pragma HLS stream variable = from_img_offset_2049_to_img_offset_2081 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2049_to_img_offset_2081
  hls::stream<Data<int16_t>> from_img_offset_2049_to_mag_x_pe_30("from_img_offset_2049_to_mag_x_pe_30");
#pragma HLS stream variable = from_img_offset_2049_to_mag_x_pe_30 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2049_to_mag_x_pe_30
  hls::stream<Data<int16_t>> from_img_offset_2049_to_mag_y_pe_31("from_img_offset_2049_to_mag_y_pe_31");
#pragma HLS stream variable = from_img_offset_2049_to_mag_y_pe_31 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2049_to_mag_y_pe_31
  hls::stream<Data<int16_t>> from_img_offset_2049_to_mag_y_pe_30("from_img_offset_2049_to_mag_y_pe_30");
#pragma HLS stream variable = from_img_offset_2049_to_mag_y_pe_30 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2049_to_mag_y_pe_30
  hls::stream<Data<uint16_t>> from_mag_y_pe_31_to_mag_y_offset_0("from_mag_y_pe_31_to_mag_y_offset_0");
#pragma HLS stream variable = from_mag_y_pe_31_to_mag_y_offset_0 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_31_to_mag_y_offset_0
  hls::stream<Data<uint16_t>> from_mag_y_pe_30_to_mag_y_offset_1("from_mag_y_pe_30_to_mag_y_offset_1");
#pragma HLS stream variable = from_mag_y_pe_30_to_mag_y_offset_1 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_30_to_mag_y_offset_1
  hls::stream<Data<int16_t>> from_mag_x_pe_30_to_mag_x_offset_1("from_mag_x_pe_30_to_mag_x_offset_1");
#pragma HLS stream variable = from_mag_x_pe_30_to_mag_x_offset_1 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_30_to_mag_x_offset_1
  hls::stream<Data<uint16_t>> from_mag_y_offset_0_to_mag_pe_31("from_mag_y_offset_0_to_mag_pe_31");
#pragma HLS stream variable = from_mag_y_offset_0_to_mag_pe_31 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_0_to_mag_pe_31
  hls::stream<Data<uint16_t>> from_mag_y_offset_1_to_mag_pe_30("from_mag_y_offset_1_to_mag_pe_30");
#pragma HLS stream variable = from_mag_y_offset_1_to_mag_pe_30 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_1_to_mag_pe_30
  hls::stream<Data<int16_t>> from_mag_x_offset_1_to_mag_pe_30("from_mag_x_offset_1_to_mag_pe_30");
#pragma HLS stream variable = from_mag_x_offset_1_to_mag_pe_30 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_1_to_mag_pe_30
  hls::stream<Data<uint16_t>> from_mag_pe_31_to_mag_bank_1("from_mag_pe_31_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_31_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_31_to_mag_bank_1
  hls::stream<Data<uint16_t>> from_mag_pe_30_to_mag_bank_1("from_mag_pe_30_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_30_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_mag_pe_30_to_mag_bank_1
  hls::stream<Data<int16_t>> from_img_offset_2080_to_mag_x_pe_1("from_img_offset_2080_to_mag_x_pe_1");
#pragma HLS stream variable = from_img_offset_2080_to_mag_x_pe_1 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2080_to_mag_x_pe_1
  hls::stream<Data<int16_t>> from_img_offset_2080_to_mag_y_pe_1("from_img_offset_2080_to_mag_y_pe_1");
#pragma HLS stream variable = from_img_offset_2080_to_mag_y_pe_1 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2080_to_mag_y_pe_1
  hls::stream<Data<int16_t>> from_img_offset_2080_to_mag_y_pe_0("from_img_offset_2080_to_mag_y_pe_0");
#pragma HLS stream variable = from_img_offset_2080_to_mag_y_pe_0 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2080_to_mag_y_pe_0
  hls::stream<Data<int16_t>> from_mag_x_pe_1_to_mag_x_offset_30("from_mag_x_pe_1_to_mag_x_offset_30");
#pragma HLS stream variable = from_mag_x_pe_1_to_mag_x_offset_30 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_1_to_mag_x_offset_30
  hls::stream<Data<uint16_t>> from_mag_y_pe_1_to_mag_y_offset_30("from_mag_y_pe_1_to_mag_y_offset_30");
#pragma HLS stream variable = from_mag_y_pe_1_to_mag_y_offset_30 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_1_to_mag_y_offset_30
  hls::stream<Data<int16_t>> from_mag_x_offset_30_to_mag_pe_1("from_mag_x_offset_30_to_mag_pe_1");
#pragma HLS stream variable = from_mag_x_offset_30_to_mag_pe_1 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_30_to_mag_pe_1
  hls::stream<Data<uint16_t>> from_mag_y_offset_30_to_mag_pe_1("from_mag_y_offset_30_to_mag_pe_1");
#pragma HLS stream variable = from_mag_y_offset_30_to_mag_pe_1 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_30_to_mag_pe_1
  hls::stream<Data<uint16_t>> from_mag_pe_1_to_mag_bank_1("from_mag_pe_1_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_1_to_mag_bank_1 depth = 3
#pragma HLS aggregate bit variable = from_mag_pe_1_to_mag_bank_1
  hls::stream<Data<int16_t>> from_img_offset_2081_to_mag_x_pe_0("from_img_offset_2081_to_mag_x_pe_0");
#pragma HLS stream variable = from_img_offset_2081_to_mag_x_pe_0 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2081_to_mag_x_pe_0
  hls::stream<Data<int16_t>> from_img_offset_2081_to_mag_y_pe_0("from_img_offset_2081_to_mag_y_pe_0");
#pragma HLS stream variable = from_img_offset_2081_to_mag_y_pe_0 depth = 3
#pragma HLS aggregate bit variable = from_img_offset_2081_to_mag_y_pe_0
  hls::stream<Data<int16_t>> from_mag_x_pe_0_to_mag_x_offset_31("from_mag_x_pe_0_to_mag_x_offset_31");
#pragma HLS stream variable = from_mag_x_pe_0_to_mag_x_offset_31 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_pe_0_to_mag_x_offset_31
  hls::stream<Data<uint16_t>> from_mag_y_pe_0_to_mag_y_offset_31("from_mag_y_pe_0_to_mag_y_offset_31");
#pragma HLS stream variable = from_mag_y_pe_0_to_mag_y_offset_31 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_pe_0_to_mag_y_offset_31
  hls::stream<Data<int16_t>> from_mag_x_offset_31_to_mag_pe_0("from_mag_x_offset_31_to_mag_pe_0");
#pragma HLS stream variable = from_mag_x_offset_31_to_mag_pe_0 depth = 3
#pragma HLS aggregate bit variable = from_mag_x_offset_31_to_mag_pe_0
  hls::stream<Data<uint16_t>> from_mag_y_offset_31_to_mag_pe_0("from_mag_y_offset_31_to_mag_pe_0");
#pragma HLS stream variable = from_mag_y_offset_31_to_mag_pe_0 depth = 3
#pragma HLS aggregate bit variable = from_mag_y_offset_31_to_mag_pe_0
  hls::stream<Data<uint16_t>> from_mag_pe_0_to_mag_bank_1("from_mag_pe_0_to_mag_bank_1");
#pragma HLS stream variable = from_mag_pe_0_to_mag_bank_1 depth = 3
#pragma HLS aggregate bit variable = from_mag_pe_0_to_mag_bank_1

#pragma HLS dataflow
  BurstRead(bank_0_img_buf, bank_0_img, coalesced_data_num);
  Module0Func(
      /*output*/ from_img_bank_0_to_img_offset_2, 
      /*output*/ from_img_bank_0_to_img_offset_0, 
      /*output*/ from_img_bank_0_to_img_offset_3, 
      /*output*/ from_img_bank_0_to_img_offset_1, 
      /*output*/ from_img_bank_0_to_img_offset_4, 
      /*output*/ from_img_bank_0_to_img_offset_5, 
      /*output*/ from_img_bank_0_to_img_offset_6, 
      /*output*/ from_img_bank_0_to_img_offset_7, 
      /*output*/ from_img_bank_0_to_img_offset_8, 
      /*output*/ from_img_bank_0_to_img_offset_9, 
      /*output*/ from_img_bank_0_to_img_offset_10, 
      /*output*/ from_img_bank_0_to_img_offset_11, 
      /*output*/ from_img_bank_0_to_img_offset_12, 
      /*output*/ from_img_bank_0_to_img_offset_13, 
      /*output*/ from_img_bank_0_to_img_offset_14, 
      /*output*/ from_img_bank_0_to_img_offset_15, 
      /*output*/ from_img_bank_0_to_img_offset_16, 
      /*output*/ from_img_bank_0_to_img_offset_17, 
      /*output*/ from_img_bank_0_to_img_offset_18, 
      /*output*/ from_img_bank_0_to_img_offset_19, 
      /*output*/ from_img_bank_0_to_img_offset_20, 
      /*output*/ from_img_bank_0_to_img_offset_21, 
      /*output*/ from_img_bank_0_to_img_offset_22, 
      /*output*/ from_img_bank_0_to_img_offset_23, 
      /*output*/ from_img_bank_0_to_img_offset_24, 
      /*output*/ from_img_bank_0_to_img_offset_25, 
      /*output*/ from_img_bank_0_to_img_offset_26, 
      /*output*/ from_img_bank_0_to_img_offset_27, 
      /*output*/ from_img_bank_0_to_img_offset_28, 
      /*output*/ from_img_bank_0_to_img_offset_29, 
      /*output*/ from_img_bank_0_to_img_offset_30, 
      /*output*/ from_img_bank_0_to_img_offset_31, 
      /* input*/ bank_0_img_buf);
  Module1Func(
      /*output*/ from_img_offset_2_to_img_offset_1026, 
      /*output*/ from_img_offset_2_to_mag_x_pe_31, 
      /*output*/ from_img_offset_2_to_mag_x_pe_29, 
      /*output*/ from_img_offset_2_to_mag_y_pe_31, 
      /*output*/ from_img_offset_2_to_mag_y_pe_30, 
      /*output*/ from_img_offset_2_to_mag_y_pe_29, 
      /* input*/ from_img_bank_0_to_img_offset_2);
  Module2Func(
      /*output*/ from_img_offset_0_to_img_offset_32, 
      /*output*/ from_img_offset_0_to_mag_x_pe_31, 
      /*output*/ from_img_offset_0_to_mag_y_pe_31, 
      /* input*/ from_img_bank_0_to_img_offset_0);
  Module1Func(
      /*output*/ from_img_offset_3_to_img_offset_1027, 
      /*output*/ from_img_offset_3_to_mag_x_pe_30, 
      /*output*/ from_img_offset_3_to_mag_x_pe_28, 
      /*output*/ from_img_offset_3_to_mag_y_pe_30, 
      /*output*/ from_img_offset_3_to_mag_y_pe_29, 
      /*output*/ from_img_offset_3_to_mag_y_pe_28, 
      /* input*/ from_img_bank_0_to_img_offset_3);
  Module3Func(
      /*output*/ from_img_offset_1_to_img_offset_33, 
      /*output*/ from_img_offset_1_to_mag_x_pe_30, 
      /*output*/ from_img_offset_1_to_mag_y_pe_31, 
      /*output*/ from_img_offset_1_to_mag_y_pe_30, 
      /* input*/ from_img_bank_0_to_img_offset_1);
  Module1Func(
      /*output*/ from_img_offset_4_to_img_offset_1028, 
      /*output*/ from_img_offset_4_to_mag_x_pe_29, 
      /*output*/ from_img_offset_4_to_mag_x_pe_27, 
      /*output*/ from_img_offset_4_to_mag_y_pe_29, 
      /*output*/ from_img_offset_4_to_mag_y_pe_28, 
      /*output*/ from_img_offset_4_to_mag_y_pe_27, 
      /* input*/ from_img_bank_0_to_img_offset_4);
  Module1Func(
      /*output*/ from_img_offset_5_to_img_offset_1029, 
      /*output*/ from_img_offset_5_to_mag_x_pe_28, 
      /*output*/ from_img_offset_5_to_mag_x_pe_26, 
      /*output*/ from_img_offset_5_to_mag_y_pe_28, 
      /*output*/ from_img_offset_5_to_mag_y_pe_27, 
      /*output*/ from_img_offset_5_to_mag_y_pe_26, 
      /* input*/ from_img_bank_0_to_img_offset_5);
  Module1Func(
      /*output*/ from_img_offset_6_to_img_offset_1030, 
      /*output*/ from_img_offset_6_to_mag_x_pe_27, 
      /*output*/ from_img_offset_6_to_mag_x_pe_25, 
      /*output*/ from_img_offset_6_to_mag_y_pe_27, 
      /*output*/ from_img_offset_6_to_mag_y_pe_26, 
      /*output*/ from_img_offset_6_to_mag_y_pe_25, 
      /* input*/ from_img_bank_0_to_img_offset_6);
  Module1Func(
      /*output*/ from_img_offset_7_to_img_offset_1031, 
      /*output*/ from_img_offset_7_to_mag_x_pe_26, 
      /*output*/ from_img_offset_7_to_mag_x_pe_24, 
      /*output*/ from_img_offset_7_to_mag_y_pe_26, 
      /*output*/ from_img_offset_7_to_mag_y_pe_25, 
      /*output*/ from_img_offset_7_to_mag_y_pe_24, 
      /* input*/ from_img_bank_0_to_img_offset_7);
  Module1Func(
      /*output*/ from_img_offset_8_to_img_offset_1032, 
      /*output*/ from_img_offset_8_to_mag_x_pe_25, 
      /*output*/ from_img_offset_8_to_mag_x_pe_23, 
      /*output*/ from_img_offset_8_to_mag_y_pe_25, 
      /*output*/ from_img_offset_8_to_mag_y_pe_24, 
      /*output*/ from_img_offset_8_to_mag_y_pe_23, 
      /* input*/ from_img_bank_0_to_img_offset_8);
  Module1Func(
      /*output*/ from_img_offset_9_to_img_offset_1033, 
      /*output*/ from_img_offset_9_to_mag_x_pe_24, 
      /*output*/ from_img_offset_9_to_mag_x_pe_22, 
      /*output*/ from_img_offset_9_to_mag_y_pe_24, 
      /*output*/ from_img_offset_9_to_mag_y_pe_23, 
      /*output*/ from_img_offset_9_to_mag_y_pe_22, 
      /* input*/ from_img_bank_0_to_img_offset_9);
  Module1Func(
      /*output*/ from_img_offset_10_to_img_offset_1034, 
      /*output*/ from_img_offset_10_to_mag_x_pe_23, 
      /*output*/ from_img_offset_10_to_mag_x_pe_21, 
      /*output*/ from_img_offset_10_to_mag_y_pe_23, 
      /*output*/ from_img_offset_10_to_mag_y_pe_22, 
      /*output*/ from_img_offset_10_to_mag_y_pe_21, 
      /* input*/ from_img_bank_0_to_img_offset_10);
  Module1Func(
      /*output*/ from_img_offset_11_to_img_offset_1035, 
      /*output*/ from_img_offset_11_to_mag_x_pe_22, 
      /*output*/ from_img_offset_11_to_mag_x_pe_20, 
      /*output*/ from_img_offset_11_to_mag_y_pe_22, 
      /*output*/ from_img_offset_11_to_mag_y_pe_21, 
      /*output*/ from_img_offset_11_to_mag_y_pe_20, 
      /* input*/ from_img_bank_0_to_img_offset_11);
  Module1Func(
      /*output*/ from_img_offset_12_to_img_offset_1036, 
      /*output*/ from_img_offset_12_to_mag_x_pe_21, 
      /*output*/ from_img_offset_12_to_mag_x_pe_19, 
      /*output*/ from_img_offset_12_to_mag_y_pe_21, 
      /*output*/ from_img_offset_12_to_mag_y_pe_20, 
      /*output*/ from_img_offset_12_to_mag_y_pe_19, 
      /* input*/ from_img_bank_0_to_img_offset_12);
  Module1Func(
      /*output*/ from_img_offset_13_to_img_offset_1037, 
      /*output*/ from_img_offset_13_to_mag_x_pe_20, 
      /*output*/ from_img_offset_13_to_mag_x_pe_18, 
      /*output*/ from_img_offset_13_to_mag_y_pe_20, 
      /*output*/ from_img_offset_13_to_mag_y_pe_19, 
      /*output*/ from_img_offset_13_to_mag_y_pe_18, 
      /* input*/ from_img_bank_0_to_img_offset_13);
  Module1Func(
      /*output*/ from_img_offset_14_to_img_offset_1038, 
      /*output*/ from_img_offset_14_to_mag_x_pe_19, 
      /*output*/ from_img_offset_14_to_mag_x_pe_17, 
      /*output*/ from_img_offset_14_to_mag_y_pe_19, 
      /*output*/ from_img_offset_14_to_mag_y_pe_18, 
      /*output*/ from_img_offset_14_to_mag_y_pe_17, 
      /* input*/ from_img_bank_0_to_img_offset_14);
  Module1Func(
      /*output*/ from_img_offset_15_to_img_offset_1039, 
      /*output*/ from_img_offset_15_to_mag_x_pe_18, 
      /*output*/ from_img_offset_15_to_mag_x_pe_16, 
      /*output*/ from_img_offset_15_to_mag_y_pe_18, 
      /*output*/ from_img_offset_15_to_mag_y_pe_17, 
      /*output*/ from_img_offset_15_to_mag_y_pe_16, 
      /* input*/ from_img_bank_0_to_img_offset_15);
  Module1Func(
      /*output*/ from_img_offset_16_to_img_offset_1040, 
      /*output*/ from_img_offset_16_to_mag_x_pe_17, 
      /*output*/ from_img_offset_16_to_mag_x_pe_15, 
      /*output*/ from_img_offset_16_to_mag_y_pe_17, 
      /*output*/ from_img_offset_16_to_mag_y_pe_16, 
      /*output*/ from_img_offset_16_to_mag_y_pe_15, 
      /* input*/ from_img_bank_0_to_img_offset_16);
  Module1Func(
      /*output*/ from_img_offset_17_to_img_offset_1041, 
      /*output*/ from_img_offset_17_to_mag_x_pe_16, 
      /*output*/ from_img_offset_17_to_mag_x_pe_14, 
      /*output*/ from_img_offset_17_to_mag_y_pe_16, 
      /*output*/ from_img_offset_17_to_mag_y_pe_15, 
      /*output*/ from_img_offset_17_to_mag_y_pe_14, 
      /* input*/ from_img_bank_0_to_img_offset_17);
  Module1Func(
      /*output*/ from_img_offset_18_to_img_offset_1042, 
      /*output*/ from_img_offset_18_to_mag_x_pe_15, 
      /*output*/ from_img_offset_18_to_mag_x_pe_13, 
      /*output*/ from_img_offset_18_to_mag_y_pe_15, 
      /*output*/ from_img_offset_18_to_mag_y_pe_14, 
      /*output*/ from_img_offset_18_to_mag_y_pe_13, 
      /* input*/ from_img_bank_0_to_img_offset_18);
  Module1Func(
      /*output*/ from_img_offset_19_to_img_offset_1043, 
      /*output*/ from_img_offset_19_to_mag_x_pe_14, 
      /*output*/ from_img_offset_19_to_mag_x_pe_12, 
      /*output*/ from_img_offset_19_to_mag_y_pe_14, 
      /*output*/ from_img_offset_19_to_mag_y_pe_13, 
      /*output*/ from_img_offset_19_to_mag_y_pe_12, 
      /* input*/ from_img_bank_0_to_img_offset_19);
  Module1Func(
      /*output*/ from_img_offset_20_to_img_offset_1044, 
      /*output*/ from_img_offset_20_to_mag_x_pe_13, 
      /*output*/ from_img_offset_20_to_mag_x_pe_11, 
      /*output*/ from_img_offset_20_to_mag_y_pe_13, 
      /*output*/ from_img_offset_20_to_mag_y_pe_12, 
      /*output*/ from_img_offset_20_to_mag_y_pe_11, 
      /* input*/ from_img_bank_0_to_img_offset_20);
  Module1Func(
      /*output*/ from_img_offset_21_to_img_offset_1045, 
      /*output*/ from_img_offset_21_to_mag_x_pe_12, 
      /*output*/ from_img_offset_21_to_mag_x_pe_10, 
      /*output*/ from_img_offset_21_to_mag_y_pe_12, 
      /*output*/ from_img_offset_21_to_mag_y_pe_11, 
      /*output*/ from_img_offset_21_to_mag_y_pe_10, 
      /* input*/ from_img_bank_0_to_img_offset_21);
  Module1Func(
      /*output*/ from_img_offset_22_to_img_offset_1046, 
      /*output*/ from_img_offset_22_to_mag_x_pe_11, 
      /*output*/ from_img_offset_22_to_mag_x_pe_9, 
      /*output*/ from_img_offset_22_to_mag_y_pe_11, 
      /*output*/ from_img_offset_22_to_mag_y_pe_10, 
      /*output*/ from_img_offset_22_to_mag_y_pe_9, 
      /* input*/ from_img_bank_0_to_img_offset_22);
  Module1Func(
      /*output*/ from_img_offset_23_to_img_offset_1047, 
      /*output*/ from_img_offset_23_to_mag_x_pe_10, 
      /*output*/ from_img_offset_23_to_mag_x_pe_8, 
      /*output*/ from_img_offset_23_to_mag_y_pe_10, 
      /*output*/ from_img_offset_23_to_mag_y_pe_9, 
      /*output*/ from_img_offset_23_to_mag_y_pe_8, 
      /* input*/ from_img_bank_0_to_img_offset_23);
  Module1Func(
      /*output*/ from_img_offset_24_to_img_offset_1048, 
      /*output*/ from_img_offset_24_to_mag_x_pe_9, 
      /*output*/ from_img_offset_24_to_mag_x_pe_7, 
      /*output*/ from_img_offset_24_to_mag_y_pe_9, 
      /*output*/ from_img_offset_24_to_mag_y_pe_8, 
      /*output*/ from_img_offset_24_to_mag_y_pe_7, 
      /* input*/ from_img_bank_0_to_img_offset_24);
  Module1Func(
      /*output*/ from_img_offset_25_to_img_offset_1049, 
      /*output*/ from_img_offset_25_to_mag_x_pe_8, 
      /*output*/ from_img_offset_25_to_mag_x_pe_6, 
      /*output*/ from_img_offset_25_to_mag_y_pe_8, 
      /*output*/ from_img_offset_25_to_mag_y_pe_7, 
      /*output*/ from_img_offset_25_to_mag_y_pe_6, 
      /* input*/ from_img_bank_0_to_img_offset_25);
  Module1Func(
      /*output*/ from_img_offset_26_to_img_offset_1050, 
      /*output*/ from_img_offset_26_to_mag_x_pe_7, 
      /*output*/ from_img_offset_26_to_mag_x_pe_5, 
      /*output*/ from_img_offset_26_to_mag_y_pe_7, 
      /*output*/ from_img_offset_26_to_mag_y_pe_6, 
      /*output*/ from_img_offset_26_to_mag_y_pe_5, 
      /* input*/ from_img_bank_0_to_img_offset_26);
  Module1Func(
      /*output*/ from_img_offset_27_to_img_offset_1051, 
      /*output*/ from_img_offset_27_to_mag_x_pe_6, 
      /*output*/ from_img_offset_27_to_mag_x_pe_4, 
      /*output*/ from_img_offset_27_to_mag_y_pe_6, 
      /*output*/ from_img_offset_27_to_mag_y_pe_5, 
      /*output*/ from_img_offset_27_to_mag_y_pe_4, 
      /* input*/ from_img_bank_0_to_img_offset_27);
  Module1Func(
      /*output*/ from_img_offset_28_to_img_offset_1052, 
      /*output*/ from_img_offset_28_to_mag_x_pe_5, 
      /*output*/ from_img_offset_28_to_mag_x_pe_3, 
      /*output*/ from_img_offset_28_to_mag_y_pe_5, 
      /*output*/ from_img_offset_28_to_mag_y_pe_4, 
      /*output*/ from_img_offset_28_to_mag_y_pe_3, 
      /* input*/ from_img_bank_0_to_img_offset_28);
  Module1Func(
      /*output*/ from_img_offset_29_to_img_offset_1053, 
      /*output*/ from_img_offset_29_to_mag_x_pe_4, 
      /*output*/ from_img_offset_29_to_mag_x_pe_2, 
      /*output*/ from_img_offset_29_to_mag_y_pe_4, 
      /*output*/ from_img_offset_29_to_mag_y_pe_3, 
      /*output*/ from_img_offset_29_to_mag_y_pe_2, 
      /* input*/ from_img_bank_0_to_img_offset_29);
  Module1Func(
      /*output*/ from_img_offset_30_to_img_offset_1054, 
      /*output*/ from_img_offset_30_to_mag_x_pe_3, 
      /*output*/ from_img_offset_30_to_mag_x_pe_1, 
      /*output*/ from_img_offset_30_to_mag_y_pe_3, 
      /*output*/ from_img_offset_30_to_mag_y_pe_2, 
      /*output*/ from_img_offset_30_to_mag_y_pe_1, 
      /* input*/ from_img_bank_0_to_img_offset_30);
  Module1Func(
      /*output*/ from_img_offset_31_to_img_offset_1055, 
      /*output*/ from_img_offset_31_to_mag_x_pe_2, 
      /*output*/ from_img_offset_31_to_mag_x_pe_0, 
      /*output*/ from_img_offset_31_to_mag_y_pe_2, 
      /*output*/ from_img_offset_31_to_mag_y_pe_1, 
      /*output*/ from_img_offset_31_to_mag_y_pe_0, 
      /* input*/ from_img_bank_0_to_img_offset_31);
  Module4Func(
      /*output*/ from_img_offset_1026_to_img_offset_2050, 
      /*output*/ from_img_offset_1026_to_mag_x_pe_31, 
      /*output*/ from_img_offset_1026_to_mag_x_pe_29, 
      /* input*/ from_img_offset_2_to_img_offset_1026);
  Module5Func(
      /*output*/ from_img_offset_32_to_img_offset_1024, 
      /*output*/ from_img_offset_32_to_mag_x_pe_1, 
      /*output*/ from_img_offset_32_to_mag_y_pe_1, 
      /*output*/ from_img_offset_32_to_mag_y_pe_0, 
      /* input*/ from_img_offset_0_to_img_offset_32);
  Module4Func(
      /*output*/ from_img_offset_1027_to_img_offset_2051, 
      /*output*/ from_img_offset_1027_to_mag_x_pe_30, 
      /*output*/ from_img_offset_1027_to_mag_x_pe_28, 
      /* input*/ from_img_offset_3_to_img_offset_1027);
  Module6Func(
      /*output*/ from_img_offset_33_to_img_offset_1025, 
      /*output*/ from_img_offset_33_to_mag_x_pe_0, 
      /*output*/ from_img_offset_33_to_mag_y_pe_0, 
      /* input*/ from_img_offset_1_to_img_offset_33);
  Module4Func(
      /*output*/ from_img_offset_1028_to_img_offset_2052, 
      /*output*/ from_img_offset_1028_to_mag_x_pe_29, 
      /*output*/ from_img_offset_1028_to_mag_x_pe_27, 
      /* input*/ from_img_offset_4_to_img_offset_1028);
  Module4Func(
      /*output*/ from_img_offset_1029_to_img_offset_2053, 
      /*output*/ from_img_offset_1029_to_mag_x_pe_28, 
      /*output*/ from_img_offset_1029_to_mag_x_pe_26, 
      /* input*/ from_img_offset_5_to_img_offset_1029);
  Module4Func(
      /*output*/ from_img_offset_1030_to_img_offset_2054, 
      /*output*/ from_img_offset_1030_to_mag_x_pe_27, 
      /*output*/ from_img_offset_1030_to_mag_x_pe_25, 
      /* input*/ from_img_offset_6_to_img_offset_1030);
  Module4Func(
      /*output*/ from_img_offset_1031_to_img_offset_2055, 
      /*output*/ from_img_offset_1031_to_mag_x_pe_26, 
      /*output*/ from_img_offset_1031_to_mag_x_pe_24, 
      /* input*/ from_img_offset_7_to_img_offset_1031);
  Module4Func(
      /*output*/ from_img_offset_1032_to_img_offset_2056, 
      /*output*/ from_img_offset_1032_to_mag_x_pe_25, 
      /*output*/ from_img_offset_1032_to_mag_x_pe_23, 
      /* input*/ from_img_offset_8_to_img_offset_1032);
  Module4Func(
      /*output*/ from_img_offset_1033_to_img_offset_2057, 
      /*output*/ from_img_offset_1033_to_mag_x_pe_24, 
      /*output*/ from_img_offset_1033_to_mag_x_pe_22, 
      /* input*/ from_img_offset_9_to_img_offset_1033);
  Module4Func(
      /*output*/ from_img_offset_1034_to_img_offset_2058, 
      /*output*/ from_img_offset_1034_to_mag_x_pe_23, 
      /*output*/ from_img_offset_1034_to_mag_x_pe_21, 
      /* input*/ from_img_offset_10_to_img_offset_1034);
  Module4Func(
      /*output*/ from_img_offset_1035_to_img_offset_2059, 
      /*output*/ from_img_offset_1035_to_mag_x_pe_22, 
      /*output*/ from_img_offset_1035_to_mag_x_pe_20, 
      /* input*/ from_img_offset_11_to_img_offset_1035);
  Module4Func(
      /*output*/ from_img_offset_1036_to_img_offset_2060, 
      /*output*/ from_img_offset_1036_to_mag_x_pe_21, 
      /*output*/ from_img_offset_1036_to_mag_x_pe_19, 
      /* input*/ from_img_offset_12_to_img_offset_1036);
  Module4Func(
      /*output*/ from_img_offset_1037_to_img_offset_2061, 
      /*output*/ from_img_offset_1037_to_mag_x_pe_20, 
      /*output*/ from_img_offset_1037_to_mag_x_pe_18, 
      /* input*/ from_img_offset_13_to_img_offset_1037);
  Module4Func(
      /*output*/ from_img_offset_1038_to_img_offset_2062, 
      /*output*/ from_img_offset_1038_to_mag_x_pe_19, 
      /*output*/ from_img_offset_1038_to_mag_x_pe_17, 
      /* input*/ from_img_offset_14_to_img_offset_1038);
  Module4Func(
      /*output*/ from_img_offset_1039_to_img_offset_2063, 
      /*output*/ from_img_offset_1039_to_mag_x_pe_18, 
      /*output*/ from_img_offset_1039_to_mag_x_pe_16, 
      /* input*/ from_img_offset_15_to_img_offset_1039);
  Module4Func(
      /*output*/ from_img_offset_1040_to_img_offset_2064, 
      /*output*/ from_img_offset_1040_to_mag_x_pe_17, 
      /*output*/ from_img_offset_1040_to_mag_x_pe_15, 
      /* input*/ from_img_offset_16_to_img_offset_1040);
  Module4Func(
      /*output*/ from_img_offset_1041_to_img_offset_2065, 
      /*output*/ from_img_offset_1041_to_mag_x_pe_16, 
      /*output*/ from_img_offset_1041_to_mag_x_pe_14, 
      /* input*/ from_img_offset_17_to_img_offset_1041);
  Module4Func(
      /*output*/ from_img_offset_1042_to_img_offset_2066, 
      /*output*/ from_img_offset_1042_to_mag_x_pe_15, 
      /*output*/ from_img_offset_1042_to_mag_x_pe_13, 
      /* input*/ from_img_offset_18_to_img_offset_1042);
  Module4Func(
      /*output*/ from_img_offset_1043_to_img_offset_2067, 
      /*output*/ from_img_offset_1043_to_mag_x_pe_14, 
      /*output*/ from_img_offset_1043_to_mag_x_pe_12, 
      /* input*/ from_img_offset_19_to_img_offset_1043);
  Module4Func(
      /*output*/ from_img_offset_1044_to_img_offset_2068, 
      /*output*/ from_img_offset_1044_to_mag_x_pe_13, 
      /*output*/ from_img_offset_1044_to_mag_x_pe_11, 
      /* input*/ from_img_offset_20_to_img_offset_1044);
  Module4Func(
      /*output*/ from_img_offset_1045_to_img_offset_2069, 
      /*output*/ from_img_offset_1045_to_mag_x_pe_12, 
      /*output*/ from_img_offset_1045_to_mag_x_pe_10, 
      /* input*/ from_img_offset_21_to_img_offset_1045);
  Module4Func(
      /*output*/ from_img_offset_1046_to_img_offset_2070, 
      /*output*/ from_img_offset_1046_to_mag_x_pe_11, 
      /*output*/ from_img_offset_1046_to_mag_x_pe_9, 
      /* input*/ from_img_offset_22_to_img_offset_1046);
  Module4Func(
      /*output*/ from_img_offset_1047_to_img_offset_2071, 
      /*output*/ from_img_offset_1047_to_mag_x_pe_10, 
      /*output*/ from_img_offset_1047_to_mag_x_pe_8, 
      /* input*/ from_img_offset_23_to_img_offset_1047);
  Module4Func(
      /*output*/ from_img_offset_1048_to_img_offset_2072, 
      /*output*/ from_img_offset_1048_to_mag_x_pe_9, 
      /*output*/ from_img_offset_1048_to_mag_x_pe_7, 
      /* input*/ from_img_offset_24_to_img_offset_1048);
  Module4Func(
      /*output*/ from_img_offset_1049_to_img_offset_2073, 
      /*output*/ from_img_offset_1049_to_mag_x_pe_8, 
      /*output*/ from_img_offset_1049_to_mag_x_pe_6, 
      /* input*/ from_img_offset_25_to_img_offset_1049);
  Module4Func(
      /*output*/ from_img_offset_1050_to_img_offset_2074, 
      /*output*/ from_img_offset_1050_to_mag_x_pe_7, 
      /*output*/ from_img_offset_1050_to_mag_x_pe_5, 
      /* input*/ from_img_offset_26_to_img_offset_1050);
  Module4Func(
      /*output*/ from_img_offset_1051_to_img_offset_2075, 
      /*output*/ from_img_offset_1051_to_mag_x_pe_6, 
      /*output*/ from_img_offset_1051_to_mag_x_pe_4, 
      /* input*/ from_img_offset_27_to_img_offset_1051);
  Module4Func(
      /*output*/ from_img_offset_1052_to_img_offset_2076, 
      /*output*/ from_img_offset_1052_to_mag_x_pe_5, 
      /*output*/ from_img_offset_1052_to_mag_x_pe_3, 
      /* input*/ from_img_offset_28_to_img_offset_1052);
  Module4Func(
      /*output*/ from_img_offset_1053_to_img_offset_2077, 
      /*output*/ from_img_offset_1053_to_mag_x_pe_4, 
      /*output*/ from_img_offset_1053_to_mag_x_pe_2, 
      /* input*/ from_img_offset_29_to_img_offset_1053);
  Module4Func(
      /*output*/ from_img_offset_1054_to_img_offset_2078, 
      /*output*/ from_img_offset_1054_to_mag_x_pe_3, 
      /*output*/ from_img_offset_1054_to_mag_x_pe_1, 
      /* input*/ from_img_offset_30_to_img_offset_1054);
  Module4Func(
      /*output*/ from_img_offset_1055_to_img_offset_2079, 
      /*output*/ from_img_offset_1055_to_mag_x_pe_2, 
      /*output*/ from_img_offset_1055_to_mag_x_pe_0, 
      /* input*/ from_img_offset_31_to_img_offset_1055);
  Module7Func(
      /*output*/ from_img_offset_2050_to_mag_x_pe_31, 
      /*output*/ from_img_offset_2050_to_mag_x_pe_29, 
      /*output*/ from_img_offset_2050_to_mag_y_pe_31, 
      /*output*/ from_img_offset_2050_to_mag_y_pe_30, 
      /*output*/ from_img_offset_2050_to_mag_y_pe_29, 
      /* input*/ from_img_offset_1026_to_img_offset_2050);
  Module8Func(
      /*output*/ from_img_offset_1024_to_img_offset_1056, 
      /*output*/ from_img_offset_1024_to_mag_x_pe_31, 
      /* input*/ from_img_offset_32_to_img_offset_1024);
  Module7Func(
      /*output*/ from_img_offset_2051_to_mag_x_pe_30, 
      /*output*/ from_img_offset_2051_to_mag_x_pe_28, 
      /*output*/ from_img_offset_2051_to_mag_y_pe_30, 
      /*output*/ from_img_offset_2051_to_mag_y_pe_29, 
      /*output*/ from_img_offset_2051_to_mag_y_pe_28, 
      /* input*/ from_img_offset_1027_to_img_offset_2051);
  Module8Func(
      /*output*/ from_img_offset_1025_to_img_offset_1057, 
      /*output*/ from_img_offset_1025_to_mag_x_pe_30, 
      /* input*/ from_img_offset_33_to_img_offset_1025);
  Module7Func(
      /*output*/ from_img_offset_2052_to_mag_x_pe_29, 
      /*output*/ from_img_offset_2052_to_mag_x_pe_27, 
      /*output*/ from_img_offset_2052_to_mag_y_pe_29, 
      /*output*/ from_img_offset_2052_to_mag_y_pe_28, 
      /*output*/ from_img_offset_2052_to_mag_y_pe_27, 
      /* input*/ from_img_offset_1028_to_img_offset_2052);
  Module9Func(
      /*output*/ from_mag_x_pe_29_to_mag_x_offset_2, 
      /* input*/ from_img_offset_2050_to_mag_x_pe_29, 
      /* input*/ from_img_offset_2052_to_mag_x_pe_29, 
      /* input*/ from_img_offset_1026_to_mag_x_pe_29, 
      /* input*/ from_img_offset_1028_to_mag_x_pe_29, 
      /* input*/ from_img_offset_2_to_mag_x_pe_29, 
      /* input*/ from_img_offset_4_to_mag_x_pe_29);
  Module10Func(
      /*output*/ from_mag_y_pe_29_to_mag_y_offset_2, 
      /* input*/ from_img_offset_4_to_mag_y_pe_29, 
      /* input*/ from_img_offset_2052_to_mag_y_pe_29, 
      /* input*/ from_img_offset_3_to_mag_y_pe_29, 
      /* input*/ from_img_offset_2051_to_mag_y_pe_29, 
      /* input*/ from_img_offset_2_to_mag_y_pe_29, 
      /* input*/ from_img_offset_2050_to_mag_y_pe_29);
  Module11Func(
      /*output*/ from_mag_x_offset_2_to_mag_pe_29, 
      /* input*/ from_mag_x_pe_29_to_mag_x_offset_2);
  Module12Func(
      /*output*/ from_mag_y_offset_2_to_mag_pe_29, 
      /* input*/ from_mag_y_pe_29_to_mag_y_offset_2);
  Module7Func(
      /*output*/ from_img_offset_2053_to_mag_x_pe_28, 
      /*output*/ from_img_offset_2053_to_mag_x_pe_26, 
      /*output*/ from_img_offset_2053_to_mag_y_pe_28, 
      /*output*/ from_img_offset_2053_to_mag_y_pe_27, 
      /*output*/ from_img_offset_2053_to_mag_y_pe_26, 
      /* input*/ from_img_offset_1029_to_img_offset_2053);
  Module9Func(
      /*output*/ from_mag_x_pe_28_to_mag_x_offset_3, 
      /* input*/ from_img_offset_2051_to_mag_x_pe_28, 
      /* input*/ from_img_offset_2053_to_mag_x_pe_28, 
      /* input*/ from_img_offset_1027_to_mag_x_pe_28, 
      /* input*/ from_img_offset_1029_to_mag_x_pe_28, 
      /* input*/ from_img_offset_3_to_mag_x_pe_28, 
      /* input*/ from_img_offset_5_to_mag_x_pe_28);
  Module10Func(
      /*output*/ from_mag_y_pe_28_to_mag_y_offset_3, 
      /* input*/ from_img_offset_5_to_mag_y_pe_28, 
      /* input*/ from_img_offset_2053_to_mag_y_pe_28, 
      /* input*/ from_img_offset_4_to_mag_y_pe_28, 
      /* input*/ from_img_offset_2052_to_mag_y_pe_28, 
      /* input*/ from_img_offset_3_to_mag_y_pe_28, 
      /* input*/ from_img_offset_2051_to_mag_y_pe_28);
  Module11Func(
      /*output*/ from_mag_x_offset_3_to_mag_pe_28, 
      /* input*/ from_mag_x_pe_28_to_mag_x_offset_3);
  Module12Func(
      /*output*/ from_mag_y_offset_3_to_mag_pe_28, 
      /* input*/ from_mag_y_pe_28_to_mag_y_offset_3);
  Module7Func(
      /*output*/ from_img_offset_2054_to_mag_x_pe_27, 
      /*output*/ from_img_offset_2054_to_mag_x_pe_25, 
      /*output*/ from_img_offset_2054_to_mag_y_pe_27, 
      /*output*/ from_img_offset_2054_to_mag_y_pe_26, 
      /*output*/ from_img_offset_2054_to_mag_y_pe_25, 
      /* input*/ from_img_offset_1030_to_img_offset_2054);
  Module9Func(
      /*output*/ from_mag_x_pe_27_to_mag_x_offset_4, 
      /* input*/ from_img_offset_2052_to_mag_x_pe_27, 
      /* input*/ from_img_offset_2054_to_mag_x_pe_27, 
      /* input*/ from_img_offset_1028_to_mag_x_pe_27, 
      /* input*/ from_img_offset_1030_to_mag_x_pe_27, 
      /* input*/ from_img_offset_4_to_mag_x_pe_27, 
      /* input*/ from_img_offset_6_to_mag_x_pe_27);
  Module10Func(
      /*output*/ from_mag_y_pe_27_to_mag_y_offset_4, 
      /* input*/ from_img_offset_6_to_mag_y_pe_27, 
      /* input*/ from_img_offset_2054_to_mag_y_pe_27, 
      /* input*/ from_img_offset_5_to_mag_y_pe_27, 
      /* input*/ from_img_offset_2053_to_mag_y_pe_27, 
      /* input*/ from_img_offset_4_to_mag_y_pe_27, 
      /* input*/ from_img_offset_2052_to_mag_y_pe_27);
  Module11Func(
      /*output*/ from_mag_x_offset_4_to_mag_pe_27, 
      /* input*/ from_mag_x_pe_27_to_mag_x_offset_4);
  Module12Func(
      /*output*/ from_mag_y_offset_4_to_mag_pe_27, 
      /* input*/ from_mag_y_pe_27_to_mag_y_offset_4);
  Module7Func(
      /*output*/ from_img_offset_2055_to_mag_x_pe_26, 
      /*output*/ from_img_offset_2055_to_mag_x_pe_24, 
      /*output*/ from_img_offset_2055_to_mag_y_pe_26, 
      /*output*/ from_img_offset_2055_to_mag_y_pe_25, 
      /*output*/ from_img_offset_2055_to_mag_y_pe_24, 
      /* input*/ from_img_offset_1031_to_img_offset_2055);
  Module9Func(
      /*output*/ from_mag_x_pe_26_to_mag_x_offset_5, 
      /* input*/ from_img_offset_2053_to_mag_x_pe_26, 
      /* input*/ from_img_offset_2055_to_mag_x_pe_26, 
      /* input*/ from_img_offset_1029_to_mag_x_pe_26, 
      /* input*/ from_img_offset_1031_to_mag_x_pe_26, 
      /* input*/ from_img_offset_5_to_mag_x_pe_26, 
      /* input*/ from_img_offset_7_to_mag_x_pe_26);
  Module10Func(
      /*output*/ from_mag_y_pe_26_to_mag_y_offset_5, 
      /* input*/ from_img_offset_7_to_mag_y_pe_26, 
      /* input*/ from_img_offset_2055_to_mag_y_pe_26, 
      /* input*/ from_img_offset_6_to_mag_y_pe_26, 
      /* input*/ from_img_offset_2054_to_mag_y_pe_26, 
      /* input*/ from_img_offset_5_to_mag_y_pe_26, 
      /* input*/ from_img_offset_2053_to_mag_y_pe_26);
  Module11Func(
      /*output*/ from_mag_x_offset_5_to_mag_pe_26, 
      /* input*/ from_mag_x_pe_26_to_mag_x_offset_5);
  Module12Func(
      /*output*/ from_mag_y_offset_5_to_mag_pe_26, 
      /* input*/ from_mag_y_pe_26_to_mag_y_offset_5);
  Module7Func(
      /*output*/ from_img_offset_2056_to_mag_x_pe_25, 
      /*output*/ from_img_offset_2056_to_mag_x_pe_23, 
      /*output*/ from_img_offset_2056_to_mag_y_pe_25, 
      /*output*/ from_img_offset_2056_to_mag_y_pe_24, 
      /*output*/ from_img_offset_2056_to_mag_y_pe_23, 
      /* input*/ from_img_offset_1032_to_img_offset_2056);
  Module9Func(
      /*output*/ from_mag_x_pe_25_to_mag_x_offset_6, 
      /* input*/ from_img_offset_2054_to_mag_x_pe_25, 
      /* input*/ from_img_offset_2056_to_mag_x_pe_25, 
      /* input*/ from_img_offset_1030_to_mag_x_pe_25, 
      /* input*/ from_img_offset_1032_to_mag_x_pe_25, 
      /* input*/ from_img_offset_6_to_mag_x_pe_25, 
      /* input*/ from_img_offset_8_to_mag_x_pe_25);
  Module10Func(
      /*output*/ from_mag_y_pe_25_to_mag_y_offset_6, 
      /* input*/ from_img_offset_8_to_mag_y_pe_25, 
      /* input*/ from_img_offset_2056_to_mag_y_pe_25, 
      /* input*/ from_img_offset_7_to_mag_y_pe_25, 
      /* input*/ from_img_offset_2055_to_mag_y_pe_25, 
      /* input*/ from_img_offset_6_to_mag_y_pe_25, 
      /* input*/ from_img_offset_2054_to_mag_y_pe_25);
  Module11Func(
      /*output*/ from_mag_x_offset_6_to_mag_pe_25, 
      /* input*/ from_mag_x_pe_25_to_mag_x_offset_6);
  Module12Func(
      /*output*/ from_mag_y_offset_6_to_mag_pe_25, 
      /* input*/ from_mag_y_pe_25_to_mag_y_offset_6);
  Module7Func(
      /*output*/ from_img_offset_2057_to_mag_x_pe_24, 
      /*output*/ from_img_offset_2057_to_mag_x_pe_22, 
      /*output*/ from_img_offset_2057_to_mag_y_pe_24, 
      /*output*/ from_img_offset_2057_to_mag_y_pe_23, 
      /*output*/ from_img_offset_2057_to_mag_y_pe_22, 
      /* input*/ from_img_offset_1033_to_img_offset_2057);
  Module9Func(
      /*output*/ from_mag_x_pe_24_to_mag_x_offset_7, 
      /* input*/ from_img_offset_2055_to_mag_x_pe_24, 
      /* input*/ from_img_offset_2057_to_mag_x_pe_24, 
      /* input*/ from_img_offset_1031_to_mag_x_pe_24, 
      /* input*/ from_img_offset_1033_to_mag_x_pe_24, 
      /* input*/ from_img_offset_7_to_mag_x_pe_24, 
      /* input*/ from_img_offset_9_to_mag_x_pe_24);
  Module10Func(
      /*output*/ from_mag_y_pe_24_to_mag_y_offset_7, 
      /* input*/ from_img_offset_9_to_mag_y_pe_24, 
      /* input*/ from_img_offset_2057_to_mag_y_pe_24, 
      /* input*/ from_img_offset_8_to_mag_y_pe_24, 
      /* input*/ from_img_offset_2056_to_mag_y_pe_24, 
      /* input*/ from_img_offset_7_to_mag_y_pe_24, 
      /* input*/ from_img_offset_2055_to_mag_y_pe_24);
  Module11Func(
      /*output*/ from_mag_x_offset_7_to_mag_pe_24, 
      /* input*/ from_mag_x_pe_24_to_mag_x_offset_7);
  Module12Func(
      /*output*/ from_mag_y_offset_7_to_mag_pe_24, 
      /* input*/ from_mag_y_pe_24_to_mag_y_offset_7);
  Module7Func(
      /*output*/ from_img_offset_2058_to_mag_x_pe_23, 
      /*output*/ from_img_offset_2058_to_mag_x_pe_21, 
      /*output*/ from_img_offset_2058_to_mag_y_pe_23, 
      /*output*/ from_img_offset_2058_to_mag_y_pe_22, 
      /*output*/ from_img_offset_2058_to_mag_y_pe_21, 
      /* input*/ from_img_offset_1034_to_img_offset_2058);
  Module9Func(
      /*output*/ from_mag_x_pe_23_to_mag_x_offset_8, 
      /* input*/ from_img_offset_2056_to_mag_x_pe_23, 
      /* input*/ from_img_offset_2058_to_mag_x_pe_23, 
      /* input*/ from_img_offset_1032_to_mag_x_pe_23, 
      /* input*/ from_img_offset_1034_to_mag_x_pe_23, 
      /* input*/ from_img_offset_8_to_mag_x_pe_23, 
      /* input*/ from_img_offset_10_to_mag_x_pe_23);
  Module10Func(
      /*output*/ from_mag_y_pe_23_to_mag_y_offset_8, 
      /* input*/ from_img_offset_10_to_mag_y_pe_23, 
      /* input*/ from_img_offset_2058_to_mag_y_pe_23, 
      /* input*/ from_img_offset_9_to_mag_y_pe_23, 
      /* input*/ from_img_offset_2057_to_mag_y_pe_23, 
      /* input*/ from_img_offset_8_to_mag_y_pe_23, 
      /* input*/ from_img_offset_2056_to_mag_y_pe_23);
  Module11Func(
      /*output*/ from_mag_x_offset_8_to_mag_pe_23, 
      /* input*/ from_mag_x_pe_23_to_mag_x_offset_8);
  Module12Func(
      /*output*/ from_mag_y_offset_8_to_mag_pe_23, 
      /* input*/ from_mag_y_pe_23_to_mag_y_offset_8);
  Module7Func(
      /*output*/ from_img_offset_2059_to_mag_x_pe_22, 
      /*output*/ from_img_offset_2059_to_mag_x_pe_20, 
      /*output*/ from_img_offset_2059_to_mag_y_pe_22, 
      /*output*/ from_img_offset_2059_to_mag_y_pe_21, 
      /*output*/ from_img_offset_2059_to_mag_y_pe_20, 
      /* input*/ from_img_offset_1035_to_img_offset_2059);
  Module9Func(
      /*output*/ from_mag_x_pe_22_to_mag_x_offset_9, 
      /* input*/ from_img_offset_2057_to_mag_x_pe_22, 
      /* input*/ from_img_offset_2059_to_mag_x_pe_22, 
      /* input*/ from_img_offset_1033_to_mag_x_pe_22, 
      /* input*/ from_img_offset_1035_to_mag_x_pe_22, 
      /* input*/ from_img_offset_9_to_mag_x_pe_22, 
      /* input*/ from_img_offset_11_to_mag_x_pe_22);
  Module10Func(
      /*output*/ from_mag_y_pe_22_to_mag_y_offset_9, 
      /* input*/ from_img_offset_11_to_mag_y_pe_22, 
      /* input*/ from_img_offset_2059_to_mag_y_pe_22, 
      /* input*/ from_img_offset_10_to_mag_y_pe_22, 
      /* input*/ from_img_offset_2058_to_mag_y_pe_22, 
      /* input*/ from_img_offset_9_to_mag_y_pe_22, 
      /* input*/ from_img_offset_2057_to_mag_y_pe_22);
  Module11Func(
      /*output*/ from_mag_x_offset_9_to_mag_pe_22, 
      /* input*/ from_mag_x_pe_22_to_mag_x_offset_9);
  Module12Func(
      /*output*/ from_mag_y_offset_9_to_mag_pe_22, 
      /* input*/ from_mag_y_pe_22_to_mag_y_offset_9);
  Module7Func(
      /*output*/ from_img_offset_2060_to_mag_x_pe_21, 
      /*output*/ from_img_offset_2060_to_mag_x_pe_19, 
      /*output*/ from_img_offset_2060_to_mag_y_pe_21, 
      /*output*/ from_img_offset_2060_to_mag_y_pe_20, 
      /*output*/ from_img_offset_2060_to_mag_y_pe_19, 
      /* input*/ from_img_offset_1036_to_img_offset_2060);
  Module9Func(
      /*output*/ from_mag_x_pe_21_to_mag_x_offset_10, 
      /* input*/ from_img_offset_2058_to_mag_x_pe_21, 
      /* input*/ from_img_offset_2060_to_mag_x_pe_21, 
      /* input*/ from_img_offset_1034_to_mag_x_pe_21, 
      /* input*/ from_img_offset_1036_to_mag_x_pe_21, 
      /* input*/ from_img_offset_10_to_mag_x_pe_21, 
      /* input*/ from_img_offset_12_to_mag_x_pe_21);
  Module10Func(
      /*output*/ from_mag_y_pe_21_to_mag_y_offset_10, 
      /* input*/ from_img_offset_12_to_mag_y_pe_21, 
      /* input*/ from_img_offset_2060_to_mag_y_pe_21, 
      /* input*/ from_img_offset_11_to_mag_y_pe_21, 
      /* input*/ from_img_offset_2059_to_mag_y_pe_21, 
      /* input*/ from_img_offset_10_to_mag_y_pe_21, 
      /* input*/ from_img_offset_2058_to_mag_y_pe_21);
  Module11Func(
      /*output*/ from_mag_x_offset_10_to_mag_pe_21, 
      /* input*/ from_mag_x_pe_21_to_mag_x_offset_10);
  Module12Func(
      /*output*/ from_mag_y_offset_10_to_mag_pe_21, 
      /* input*/ from_mag_y_pe_21_to_mag_y_offset_10);
  Module7Func(
      /*output*/ from_img_offset_2061_to_mag_x_pe_20, 
      /*output*/ from_img_offset_2061_to_mag_x_pe_18, 
      /*output*/ from_img_offset_2061_to_mag_y_pe_20, 
      /*output*/ from_img_offset_2061_to_mag_y_pe_19, 
      /*output*/ from_img_offset_2061_to_mag_y_pe_18, 
      /* input*/ from_img_offset_1037_to_img_offset_2061);
  Module9Func(
      /*output*/ from_mag_x_pe_20_to_mag_x_offset_11, 
      /* input*/ from_img_offset_2059_to_mag_x_pe_20, 
      /* input*/ from_img_offset_2061_to_mag_x_pe_20, 
      /* input*/ from_img_offset_1035_to_mag_x_pe_20, 
      /* input*/ from_img_offset_1037_to_mag_x_pe_20, 
      /* input*/ from_img_offset_11_to_mag_x_pe_20, 
      /* input*/ from_img_offset_13_to_mag_x_pe_20);
  Module10Func(
      /*output*/ from_mag_y_pe_20_to_mag_y_offset_11, 
      /* input*/ from_img_offset_13_to_mag_y_pe_20, 
      /* input*/ from_img_offset_2061_to_mag_y_pe_20, 
      /* input*/ from_img_offset_12_to_mag_y_pe_20, 
      /* input*/ from_img_offset_2060_to_mag_y_pe_20, 
      /* input*/ from_img_offset_11_to_mag_y_pe_20, 
      /* input*/ from_img_offset_2059_to_mag_y_pe_20);
  Module11Func(
      /*output*/ from_mag_x_offset_11_to_mag_pe_20, 
      /* input*/ from_mag_x_pe_20_to_mag_x_offset_11);
  Module12Func(
      /*output*/ from_mag_y_offset_11_to_mag_pe_20, 
      /* input*/ from_mag_y_pe_20_to_mag_y_offset_11);
  Module7Func(
      /*output*/ from_img_offset_2062_to_mag_x_pe_19, 
      /*output*/ from_img_offset_2062_to_mag_x_pe_17, 
      /*output*/ from_img_offset_2062_to_mag_y_pe_19, 
      /*output*/ from_img_offset_2062_to_mag_y_pe_18, 
      /*output*/ from_img_offset_2062_to_mag_y_pe_17, 
      /* input*/ from_img_offset_1038_to_img_offset_2062);
  Module9Func(
      /*output*/ from_mag_x_pe_19_to_mag_x_offset_12, 
      /* input*/ from_img_offset_2060_to_mag_x_pe_19, 
      /* input*/ from_img_offset_2062_to_mag_x_pe_19, 
      /* input*/ from_img_offset_1036_to_mag_x_pe_19, 
      /* input*/ from_img_offset_1038_to_mag_x_pe_19, 
      /* input*/ from_img_offset_12_to_mag_x_pe_19, 
      /* input*/ from_img_offset_14_to_mag_x_pe_19);
  Module10Func(
      /*output*/ from_mag_y_pe_19_to_mag_y_offset_12, 
      /* input*/ from_img_offset_14_to_mag_y_pe_19, 
      /* input*/ from_img_offset_2062_to_mag_y_pe_19, 
      /* input*/ from_img_offset_13_to_mag_y_pe_19, 
      /* input*/ from_img_offset_2061_to_mag_y_pe_19, 
      /* input*/ from_img_offset_12_to_mag_y_pe_19, 
      /* input*/ from_img_offset_2060_to_mag_y_pe_19);
  Module11Func(
      /*output*/ from_mag_x_offset_12_to_mag_pe_19, 
      /* input*/ from_mag_x_pe_19_to_mag_x_offset_12);
  Module12Func(
      /*output*/ from_mag_y_offset_12_to_mag_pe_19, 
      /* input*/ from_mag_y_pe_19_to_mag_y_offset_12);
  Module7Func(
      /*output*/ from_img_offset_2063_to_mag_x_pe_18, 
      /*output*/ from_img_offset_2063_to_mag_x_pe_16, 
      /*output*/ from_img_offset_2063_to_mag_y_pe_18, 
      /*output*/ from_img_offset_2063_to_mag_y_pe_17, 
      /*output*/ from_img_offset_2063_to_mag_y_pe_16, 
      /* input*/ from_img_offset_1039_to_img_offset_2063);
  Module9Func(
      /*output*/ from_mag_x_pe_18_to_mag_x_offset_13, 
      /* input*/ from_img_offset_2061_to_mag_x_pe_18, 
      /* input*/ from_img_offset_2063_to_mag_x_pe_18, 
      /* input*/ from_img_offset_1037_to_mag_x_pe_18, 
      /* input*/ from_img_offset_1039_to_mag_x_pe_18, 
      /* input*/ from_img_offset_13_to_mag_x_pe_18, 
      /* input*/ from_img_offset_15_to_mag_x_pe_18);
  Module10Func(
      /*output*/ from_mag_y_pe_18_to_mag_y_offset_13, 
      /* input*/ from_img_offset_15_to_mag_y_pe_18, 
      /* input*/ from_img_offset_2063_to_mag_y_pe_18, 
      /* input*/ from_img_offset_14_to_mag_y_pe_18, 
      /* input*/ from_img_offset_2062_to_mag_y_pe_18, 
      /* input*/ from_img_offset_13_to_mag_y_pe_18, 
      /* input*/ from_img_offset_2061_to_mag_y_pe_18);
  Module11Func(
      /*output*/ from_mag_x_offset_13_to_mag_pe_18, 
      /* input*/ from_mag_x_pe_18_to_mag_x_offset_13);
  Module12Func(
      /*output*/ from_mag_y_offset_13_to_mag_pe_18, 
      /* input*/ from_mag_y_pe_18_to_mag_y_offset_13);
  Module7Func(
      /*output*/ from_img_offset_2064_to_mag_x_pe_17, 
      /*output*/ from_img_offset_2064_to_mag_x_pe_15, 
      /*output*/ from_img_offset_2064_to_mag_y_pe_17, 
      /*output*/ from_img_offset_2064_to_mag_y_pe_16, 
      /*output*/ from_img_offset_2064_to_mag_y_pe_15, 
      /* input*/ from_img_offset_1040_to_img_offset_2064);
  Module9Func(
      /*output*/ from_mag_x_pe_17_to_mag_x_offset_14, 
      /* input*/ from_img_offset_2062_to_mag_x_pe_17, 
      /* input*/ from_img_offset_2064_to_mag_x_pe_17, 
      /* input*/ from_img_offset_1038_to_mag_x_pe_17, 
      /* input*/ from_img_offset_1040_to_mag_x_pe_17, 
      /* input*/ from_img_offset_14_to_mag_x_pe_17, 
      /* input*/ from_img_offset_16_to_mag_x_pe_17);
  Module10Func(
      /*output*/ from_mag_y_pe_17_to_mag_y_offset_14, 
      /* input*/ from_img_offset_16_to_mag_y_pe_17, 
      /* input*/ from_img_offset_2064_to_mag_y_pe_17, 
      /* input*/ from_img_offset_15_to_mag_y_pe_17, 
      /* input*/ from_img_offset_2063_to_mag_y_pe_17, 
      /* input*/ from_img_offset_14_to_mag_y_pe_17, 
      /* input*/ from_img_offset_2062_to_mag_y_pe_17);
  Module11Func(
      /*output*/ from_mag_x_offset_14_to_mag_pe_17, 
      /* input*/ from_mag_x_pe_17_to_mag_x_offset_14);
  Module12Func(
      /*output*/ from_mag_y_offset_14_to_mag_pe_17, 
      /* input*/ from_mag_y_pe_17_to_mag_y_offset_14);
  Module7Func(
      /*output*/ from_img_offset_2065_to_mag_x_pe_16, 
      /*output*/ from_img_offset_2065_to_mag_x_pe_14, 
      /*output*/ from_img_offset_2065_to_mag_y_pe_16, 
      /*output*/ from_img_offset_2065_to_mag_y_pe_15, 
      /*output*/ from_img_offset_2065_to_mag_y_pe_14, 
      /* input*/ from_img_offset_1041_to_img_offset_2065);
  Module9Func(
      /*output*/ from_mag_x_pe_16_to_mag_x_offset_15, 
      /* input*/ from_img_offset_2063_to_mag_x_pe_16, 
      /* input*/ from_img_offset_2065_to_mag_x_pe_16, 
      /* input*/ from_img_offset_1039_to_mag_x_pe_16, 
      /* input*/ from_img_offset_1041_to_mag_x_pe_16, 
      /* input*/ from_img_offset_15_to_mag_x_pe_16, 
      /* input*/ from_img_offset_17_to_mag_x_pe_16);
  Module10Func(
      /*output*/ from_mag_y_pe_16_to_mag_y_offset_15, 
      /* input*/ from_img_offset_17_to_mag_y_pe_16, 
      /* input*/ from_img_offset_2065_to_mag_y_pe_16, 
      /* input*/ from_img_offset_16_to_mag_y_pe_16, 
      /* input*/ from_img_offset_2064_to_mag_y_pe_16, 
      /* input*/ from_img_offset_15_to_mag_y_pe_16, 
      /* input*/ from_img_offset_2063_to_mag_y_pe_16);
  Module11Func(
      /*output*/ from_mag_x_offset_15_to_mag_pe_16, 
      /* input*/ from_mag_x_pe_16_to_mag_x_offset_15);
  Module12Func(
      /*output*/ from_mag_y_offset_15_to_mag_pe_16, 
      /* input*/ from_mag_y_pe_16_to_mag_y_offset_15);
  Module7Func(
      /*output*/ from_img_offset_2066_to_mag_x_pe_15, 
      /*output*/ from_img_offset_2066_to_mag_x_pe_13, 
      /*output*/ from_img_offset_2066_to_mag_y_pe_15, 
      /*output*/ from_img_offset_2066_to_mag_y_pe_14, 
      /*output*/ from_img_offset_2066_to_mag_y_pe_13, 
      /* input*/ from_img_offset_1042_to_img_offset_2066);
  Module9Func(
      /*output*/ from_mag_x_pe_15_to_mag_x_offset_16, 
      /* input*/ from_img_offset_2064_to_mag_x_pe_15, 
      /* input*/ from_img_offset_2066_to_mag_x_pe_15, 
      /* input*/ from_img_offset_1040_to_mag_x_pe_15, 
      /* input*/ from_img_offset_1042_to_mag_x_pe_15, 
      /* input*/ from_img_offset_16_to_mag_x_pe_15, 
      /* input*/ from_img_offset_18_to_mag_x_pe_15);
  Module10Func(
      /*output*/ from_mag_y_pe_15_to_mag_y_offset_16, 
      /* input*/ from_img_offset_18_to_mag_y_pe_15, 
      /* input*/ from_img_offset_2066_to_mag_y_pe_15, 
      /* input*/ from_img_offset_17_to_mag_y_pe_15, 
      /* input*/ from_img_offset_2065_to_mag_y_pe_15, 
      /* input*/ from_img_offset_16_to_mag_y_pe_15, 
      /* input*/ from_img_offset_2064_to_mag_y_pe_15);
  Module11Func(
      /*output*/ from_mag_x_offset_16_to_mag_pe_15, 
      /* input*/ from_mag_x_pe_15_to_mag_x_offset_16);
  Module12Func(
      /*output*/ from_mag_y_offset_16_to_mag_pe_15, 
      /* input*/ from_mag_y_pe_15_to_mag_y_offset_16);
  Module7Func(
      /*output*/ from_img_offset_2067_to_mag_x_pe_14, 
      /*output*/ from_img_offset_2067_to_mag_x_pe_12, 
      /*output*/ from_img_offset_2067_to_mag_y_pe_14, 
      /*output*/ from_img_offset_2067_to_mag_y_pe_13, 
      /*output*/ from_img_offset_2067_to_mag_y_pe_12, 
      /* input*/ from_img_offset_1043_to_img_offset_2067);
  Module9Func(
      /*output*/ from_mag_x_pe_14_to_mag_x_offset_17, 
      /* input*/ from_img_offset_2065_to_mag_x_pe_14, 
      /* input*/ from_img_offset_2067_to_mag_x_pe_14, 
      /* input*/ from_img_offset_1041_to_mag_x_pe_14, 
      /* input*/ from_img_offset_1043_to_mag_x_pe_14, 
      /* input*/ from_img_offset_17_to_mag_x_pe_14, 
      /* input*/ from_img_offset_19_to_mag_x_pe_14);
  Module10Func(
      /*output*/ from_mag_y_pe_14_to_mag_y_offset_17, 
      /* input*/ from_img_offset_19_to_mag_y_pe_14, 
      /* input*/ from_img_offset_2067_to_mag_y_pe_14, 
      /* input*/ from_img_offset_18_to_mag_y_pe_14, 
      /* input*/ from_img_offset_2066_to_mag_y_pe_14, 
      /* input*/ from_img_offset_17_to_mag_y_pe_14, 
      /* input*/ from_img_offset_2065_to_mag_y_pe_14);
  Module11Func(
      /*output*/ from_mag_x_offset_17_to_mag_pe_14, 
      /* input*/ from_mag_x_pe_14_to_mag_x_offset_17);
  Module12Func(
      /*output*/ from_mag_y_offset_17_to_mag_pe_14, 
      /* input*/ from_mag_y_pe_14_to_mag_y_offset_17);
  Module7Func(
      /*output*/ from_img_offset_2068_to_mag_x_pe_13, 
      /*output*/ from_img_offset_2068_to_mag_x_pe_11, 
      /*output*/ from_img_offset_2068_to_mag_y_pe_13, 
      /*output*/ from_img_offset_2068_to_mag_y_pe_12, 
      /*output*/ from_img_offset_2068_to_mag_y_pe_11, 
      /* input*/ from_img_offset_1044_to_img_offset_2068);
  Module9Func(
      /*output*/ from_mag_x_pe_13_to_mag_x_offset_18, 
      /* input*/ from_img_offset_2066_to_mag_x_pe_13, 
      /* input*/ from_img_offset_2068_to_mag_x_pe_13, 
      /* input*/ from_img_offset_1042_to_mag_x_pe_13, 
      /* input*/ from_img_offset_1044_to_mag_x_pe_13, 
      /* input*/ from_img_offset_18_to_mag_x_pe_13, 
      /* input*/ from_img_offset_20_to_mag_x_pe_13);
  Module10Func(
      /*output*/ from_mag_y_pe_13_to_mag_y_offset_18, 
      /* input*/ from_img_offset_20_to_mag_y_pe_13, 
      /* input*/ from_img_offset_2068_to_mag_y_pe_13, 
      /* input*/ from_img_offset_19_to_mag_y_pe_13, 
      /* input*/ from_img_offset_2067_to_mag_y_pe_13, 
      /* input*/ from_img_offset_18_to_mag_y_pe_13, 
      /* input*/ from_img_offset_2066_to_mag_y_pe_13);
  Module11Func(
      /*output*/ from_mag_x_offset_18_to_mag_pe_13, 
      /* input*/ from_mag_x_pe_13_to_mag_x_offset_18);
  Module12Func(
      /*output*/ from_mag_y_offset_18_to_mag_pe_13, 
      /* input*/ from_mag_y_pe_13_to_mag_y_offset_18);
  Module7Func(
      /*output*/ from_img_offset_2069_to_mag_x_pe_12, 
      /*output*/ from_img_offset_2069_to_mag_x_pe_10, 
      /*output*/ from_img_offset_2069_to_mag_y_pe_12, 
      /*output*/ from_img_offset_2069_to_mag_y_pe_11, 
      /*output*/ from_img_offset_2069_to_mag_y_pe_10, 
      /* input*/ from_img_offset_1045_to_img_offset_2069);
  Module9Func(
      /*output*/ from_mag_x_pe_12_to_mag_x_offset_19, 
      /* input*/ from_img_offset_2067_to_mag_x_pe_12, 
      /* input*/ from_img_offset_2069_to_mag_x_pe_12, 
      /* input*/ from_img_offset_1043_to_mag_x_pe_12, 
      /* input*/ from_img_offset_1045_to_mag_x_pe_12, 
      /* input*/ from_img_offset_19_to_mag_x_pe_12, 
      /* input*/ from_img_offset_21_to_mag_x_pe_12);
  Module10Func(
      /*output*/ from_mag_y_pe_12_to_mag_y_offset_19, 
      /* input*/ from_img_offset_21_to_mag_y_pe_12, 
      /* input*/ from_img_offset_2069_to_mag_y_pe_12, 
      /* input*/ from_img_offset_20_to_mag_y_pe_12, 
      /* input*/ from_img_offset_2068_to_mag_y_pe_12, 
      /* input*/ from_img_offset_19_to_mag_y_pe_12, 
      /* input*/ from_img_offset_2067_to_mag_y_pe_12);
  Module11Func(
      /*output*/ from_mag_x_offset_19_to_mag_pe_12, 
      /* input*/ from_mag_x_pe_12_to_mag_x_offset_19);
  Module12Func(
      /*output*/ from_mag_y_offset_19_to_mag_pe_12, 
      /* input*/ from_mag_y_pe_12_to_mag_y_offset_19);
  Module7Func(
      /*output*/ from_img_offset_2070_to_mag_x_pe_11, 
      /*output*/ from_img_offset_2070_to_mag_x_pe_9, 
      /*output*/ from_img_offset_2070_to_mag_y_pe_11, 
      /*output*/ from_img_offset_2070_to_mag_y_pe_10, 
      /*output*/ from_img_offset_2070_to_mag_y_pe_9, 
      /* input*/ from_img_offset_1046_to_img_offset_2070);
  Module9Func(
      /*output*/ from_mag_x_pe_11_to_mag_x_offset_20, 
      /* input*/ from_img_offset_2068_to_mag_x_pe_11, 
      /* input*/ from_img_offset_2070_to_mag_x_pe_11, 
      /* input*/ from_img_offset_1044_to_mag_x_pe_11, 
      /* input*/ from_img_offset_1046_to_mag_x_pe_11, 
      /* input*/ from_img_offset_20_to_mag_x_pe_11, 
      /* input*/ from_img_offset_22_to_mag_x_pe_11);
  Module10Func(
      /*output*/ from_mag_y_pe_11_to_mag_y_offset_20, 
      /* input*/ from_img_offset_22_to_mag_y_pe_11, 
      /* input*/ from_img_offset_2070_to_mag_y_pe_11, 
      /* input*/ from_img_offset_21_to_mag_y_pe_11, 
      /* input*/ from_img_offset_2069_to_mag_y_pe_11, 
      /* input*/ from_img_offset_20_to_mag_y_pe_11, 
      /* input*/ from_img_offset_2068_to_mag_y_pe_11);
  Module11Func(
      /*output*/ from_mag_x_offset_20_to_mag_pe_11, 
      /* input*/ from_mag_x_pe_11_to_mag_x_offset_20);
  Module12Func(
      /*output*/ from_mag_y_offset_20_to_mag_pe_11, 
      /* input*/ from_mag_y_pe_11_to_mag_y_offset_20);
  Module7Func(
      /*output*/ from_img_offset_2071_to_mag_x_pe_10, 
      /*output*/ from_img_offset_2071_to_mag_x_pe_8, 
      /*output*/ from_img_offset_2071_to_mag_y_pe_10, 
      /*output*/ from_img_offset_2071_to_mag_y_pe_9, 
      /*output*/ from_img_offset_2071_to_mag_y_pe_8, 
      /* input*/ from_img_offset_1047_to_img_offset_2071);
  Module9Func(
      /*output*/ from_mag_x_pe_10_to_mag_x_offset_21, 
      /* input*/ from_img_offset_2069_to_mag_x_pe_10, 
      /* input*/ from_img_offset_2071_to_mag_x_pe_10, 
      /* input*/ from_img_offset_1045_to_mag_x_pe_10, 
      /* input*/ from_img_offset_1047_to_mag_x_pe_10, 
      /* input*/ from_img_offset_21_to_mag_x_pe_10, 
      /* input*/ from_img_offset_23_to_mag_x_pe_10);
  Module10Func(
      /*output*/ from_mag_y_pe_10_to_mag_y_offset_21, 
      /* input*/ from_img_offset_23_to_mag_y_pe_10, 
      /* input*/ from_img_offset_2071_to_mag_y_pe_10, 
      /* input*/ from_img_offset_22_to_mag_y_pe_10, 
      /* input*/ from_img_offset_2070_to_mag_y_pe_10, 
      /* input*/ from_img_offset_21_to_mag_y_pe_10, 
      /* input*/ from_img_offset_2069_to_mag_y_pe_10);
  Module11Func(
      /*output*/ from_mag_x_offset_21_to_mag_pe_10, 
      /* input*/ from_mag_x_pe_10_to_mag_x_offset_21);
  Module12Func(
      /*output*/ from_mag_y_offset_21_to_mag_pe_10, 
      /* input*/ from_mag_y_pe_10_to_mag_y_offset_21);
  Module7Func(
      /*output*/ from_img_offset_2072_to_mag_x_pe_9, 
      /*output*/ from_img_offset_2072_to_mag_x_pe_7, 
      /*output*/ from_img_offset_2072_to_mag_y_pe_9, 
      /*output*/ from_img_offset_2072_to_mag_y_pe_8, 
      /*output*/ from_img_offset_2072_to_mag_y_pe_7, 
      /* input*/ from_img_offset_1048_to_img_offset_2072);
  Module9Func(
      /*output*/ from_mag_x_pe_9_to_mag_x_offset_22, 
      /* input*/ from_img_offset_2070_to_mag_x_pe_9, 
      /* input*/ from_img_offset_2072_to_mag_x_pe_9, 
      /* input*/ from_img_offset_1046_to_mag_x_pe_9, 
      /* input*/ from_img_offset_1048_to_mag_x_pe_9, 
      /* input*/ from_img_offset_22_to_mag_x_pe_9, 
      /* input*/ from_img_offset_24_to_mag_x_pe_9);
  Module10Func(
      /*output*/ from_mag_y_pe_9_to_mag_y_offset_22, 
      /* input*/ from_img_offset_24_to_mag_y_pe_9, 
      /* input*/ from_img_offset_2072_to_mag_y_pe_9, 
      /* input*/ from_img_offset_23_to_mag_y_pe_9, 
      /* input*/ from_img_offset_2071_to_mag_y_pe_9, 
      /* input*/ from_img_offset_22_to_mag_y_pe_9, 
      /* input*/ from_img_offset_2070_to_mag_y_pe_9);
  Module11Func(
      /*output*/ from_mag_x_offset_22_to_mag_pe_9, 
      /* input*/ from_mag_x_pe_9_to_mag_x_offset_22);
  Module12Func(
      /*output*/ from_mag_y_offset_22_to_mag_pe_9, 
      /* input*/ from_mag_y_pe_9_to_mag_y_offset_22);
  Module7Func(
      /*output*/ from_img_offset_2073_to_mag_x_pe_8, 
      /*output*/ from_img_offset_2073_to_mag_x_pe_6, 
      /*output*/ from_img_offset_2073_to_mag_y_pe_8, 
      /*output*/ from_img_offset_2073_to_mag_y_pe_7, 
      /*output*/ from_img_offset_2073_to_mag_y_pe_6, 
      /* input*/ from_img_offset_1049_to_img_offset_2073);
  Module9Func(
      /*output*/ from_mag_x_pe_8_to_mag_x_offset_23, 
      /* input*/ from_img_offset_2071_to_mag_x_pe_8, 
      /* input*/ from_img_offset_2073_to_mag_x_pe_8, 
      /* input*/ from_img_offset_1047_to_mag_x_pe_8, 
      /* input*/ from_img_offset_1049_to_mag_x_pe_8, 
      /* input*/ from_img_offset_23_to_mag_x_pe_8, 
      /* input*/ from_img_offset_25_to_mag_x_pe_8);
  Module10Func(
      /*output*/ from_mag_y_pe_8_to_mag_y_offset_23, 
      /* input*/ from_img_offset_25_to_mag_y_pe_8, 
      /* input*/ from_img_offset_2073_to_mag_y_pe_8, 
      /* input*/ from_img_offset_24_to_mag_y_pe_8, 
      /* input*/ from_img_offset_2072_to_mag_y_pe_8, 
      /* input*/ from_img_offset_23_to_mag_y_pe_8, 
      /* input*/ from_img_offset_2071_to_mag_y_pe_8);
  Module11Func(
      /*output*/ from_mag_x_offset_23_to_mag_pe_8, 
      /* input*/ from_mag_x_pe_8_to_mag_x_offset_23);
  Module12Func(
      /*output*/ from_mag_y_offset_23_to_mag_pe_8, 
      /* input*/ from_mag_y_pe_8_to_mag_y_offset_23);
  Module7Func(
      /*output*/ from_img_offset_2074_to_mag_x_pe_7, 
      /*output*/ from_img_offset_2074_to_mag_x_pe_5, 
      /*output*/ from_img_offset_2074_to_mag_y_pe_7, 
      /*output*/ from_img_offset_2074_to_mag_y_pe_6, 
      /*output*/ from_img_offset_2074_to_mag_y_pe_5, 
      /* input*/ from_img_offset_1050_to_img_offset_2074);
  Module9Func(
      /*output*/ from_mag_x_pe_7_to_mag_x_offset_24, 
      /* input*/ from_img_offset_2072_to_mag_x_pe_7, 
      /* input*/ from_img_offset_2074_to_mag_x_pe_7, 
      /* input*/ from_img_offset_1048_to_mag_x_pe_7, 
      /* input*/ from_img_offset_1050_to_mag_x_pe_7, 
      /* input*/ from_img_offset_24_to_mag_x_pe_7, 
      /* input*/ from_img_offset_26_to_mag_x_pe_7);
  Module10Func(
      /*output*/ from_mag_y_pe_7_to_mag_y_offset_24, 
      /* input*/ from_img_offset_26_to_mag_y_pe_7, 
      /* input*/ from_img_offset_2074_to_mag_y_pe_7, 
      /* input*/ from_img_offset_25_to_mag_y_pe_7, 
      /* input*/ from_img_offset_2073_to_mag_y_pe_7, 
      /* input*/ from_img_offset_24_to_mag_y_pe_7, 
      /* input*/ from_img_offset_2072_to_mag_y_pe_7);
  Module11Func(
      /*output*/ from_mag_x_offset_24_to_mag_pe_7, 
      /* input*/ from_mag_x_pe_7_to_mag_x_offset_24);
  Module12Func(
      /*output*/ from_mag_y_offset_24_to_mag_pe_7, 
      /* input*/ from_mag_y_pe_7_to_mag_y_offset_24);
  Module7Func(
      /*output*/ from_img_offset_2075_to_mag_x_pe_6, 
      /*output*/ from_img_offset_2075_to_mag_x_pe_4, 
      /*output*/ from_img_offset_2075_to_mag_y_pe_6, 
      /*output*/ from_img_offset_2075_to_mag_y_pe_5, 
      /*output*/ from_img_offset_2075_to_mag_y_pe_4, 
      /* input*/ from_img_offset_1051_to_img_offset_2075);
  Module9Func(
      /*output*/ from_mag_x_pe_6_to_mag_x_offset_25, 
      /* input*/ from_img_offset_2073_to_mag_x_pe_6, 
      /* input*/ from_img_offset_2075_to_mag_x_pe_6, 
      /* input*/ from_img_offset_1049_to_mag_x_pe_6, 
      /* input*/ from_img_offset_1051_to_mag_x_pe_6, 
      /* input*/ from_img_offset_25_to_mag_x_pe_6, 
      /* input*/ from_img_offset_27_to_mag_x_pe_6);
  Module10Func(
      /*output*/ from_mag_y_pe_6_to_mag_y_offset_25, 
      /* input*/ from_img_offset_27_to_mag_y_pe_6, 
      /* input*/ from_img_offset_2075_to_mag_y_pe_6, 
      /* input*/ from_img_offset_26_to_mag_y_pe_6, 
      /* input*/ from_img_offset_2074_to_mag_y_pe_6, 
      /* input*/ from_img_offset_25_to_mag_y_pe_6, 
      /* input*/ from_img_offset_2073_to_mag_y_pe_6);
  Module11Func(
      /*output*/ from_mag_x_offset_25_to_mag_pe_6, 
      /* input*/ from_mag_x_pe_6_to_mag_x_offset_25);
  Module12Func(
      /*output*/ from_mag_y_offset_25_to_mag_pe_6, 
      /* input*/ from_mag_y_pe_6_to_mag_y_offset_25);
  Module7Func(
      /*output*/ from_img_offset_2076_to_mag_x_pe_5, 
      /*output*/ from_img_offset_2076_to_mag_x_pe_3, 
      /*output*/ from_img_offset_2076_to_mag_y_pe_5, 
      /*output*/ from_img_offset_2076_to_mag_y_pe_4, 
      /*output*/ from_img_offset_2076_to_mag_y_pe_3, 
      /* input*/ from_img_offset_1052_to_img_offset_2076);
  Module9Func(
      /*output*/ from_mag_x_pe_5_to_mag_x_offset_26, 
      /* input*/ from_img_offset_2074_to_mag_x_pe_5, 
      /* input*/ from_img_offset_2076_to_mag_x_pe_5, 
      /* input*/ from_img_offset_1050_to_mag_x_pe_5, 
      /* input*/ from_img_offset_1052_to_mag_x_pe_5, 
      /* input*/ from_img_offset_26_to_mag_x_pe_5, 
      /* input*/ from_img_offset_28_to_mag_x_pe_5);
  Module10Func(
      /*output*/ from_mag_y_pe_5_to_mag_y_offset_26, 
      /* input*/ from_img_offset_28_to_mag_y_pe_5, 
      /* input*/ from_img_offset_2076_to_mag_y_pe_5, 
      /* input*/ from_img_offset_27_to_mag_y_pe_5, 
      /* input*/ from_img_offset_2075_to_mag_y_pe_5, 
      /* input*/ from_img_offset_26_to_mag_y_pe_5, 
      /* input*/ from_img_offset_2074_to_mag_y_pe_5);
  Module11Func(
      /*output*/ from_mag_x_offset_26_to_mag_pe_5, 
      /* input*/ from_mag_x_pe_5_to_mag_x_offset_26);
  Module12Func(
      /*output*/ from_mag_y_offset_26_to_mag_pe_5, 
      /* input*/ from_mag_y_pe_5_to_mag_y_offset_26);
  Module7Func(
      /*output*/ from_img_offset_2077_to_mag_x_pe_4, 
      /*output*/ from_img_offset_2077_to_mag_x_pe_2, 
      /*output*/ from_img_offset_2077_to_mag_y_pe_4, 
      /*output*/ from_img_offset_2077_to_mag_y_pe_3, 
      /*output*/ from_img_offset_2077_to_mag_y_pe_2, 
      /* input*/ from_img_offset_1053_to_img_offset_2077);
  Module9Func(
      /*output*/ from_mag_x_pe_4_to_mag_x_offset_27, 
      /* input*/ from_img_offset_2075_to_mag_x_pe_4, 
      /* input*/ from_img_offset_2077_to_mag_x_pe_4, 
      /* input*/ from_img_offset_1051_to_mag_x_pe_4, 
      /* input*/ from_img_offset_1053_to_mag_x_pe_4, 
      /* input*/ from_img_offset_27_to_mag_x_pe_4, 
      /* input*/ from_img_offset_29_to_mag_x_pe_4);
  Module10Func(
      /*output*/ from_mag_y_pe_4_to_mag_y_offset_27, 
      /* input*/ from_img_offset_29_to_mag_y_pe_4, 
      /* input*/ from_img_offset_2077_to_mag_y_pe_4, 
      /* input*/ from_img_offset_28_to_mag_y_pe_4, 
      /* input*/ from_img_offset_2076_to_mag_y_pe_4, 
      /* input*/ from_img_offset_27_to_mag_y_pe_4, 
      /* input*/ from_img_offset_2075_to_mag_y_pe_4);
  Module11Func(
      /*output*/ from_mag_x_offset_27_to_mag_pe_4, 
      /* input*/ from_mag_x_pe_4_to_mag_x_offset_27);
  Module12Func(
      /*output*/ from_mag_y_offset_27_to_mag_pe_4, 
      /* input*/ from_mag_y_pe_4_to_mag_y_offset_27);
  Module7Func(
      /*output*/ from_img_offset_2078_to_mag_x_pe_3, 
      /*output*/ from_img_offset_2078_to_mag_x_pe_1, 
      /*output*/ from_img_offset_2078_to_mag_y_pe_3, 
      /*output*/ from_img_offset_2078_to_mag_y_pe_2, 
      /*output*/ from_img_offset_2078_to_mag_y_pe_1, 
      /* input*/ from_img_offset_1054_to_img_offset_2078);
  Module9Func(
      /*output*/ from_mag_x_pe_3_to_mag_x_offset_28, 
      /* input*/ from_img_offset_2076_to_mag_x_pe_3, 
      /* input*/ from_img_offset_2078_to_mag_x_pe_3, 
      /* input*/ from_img_offset_1052_to_mag_x_pe_3, 
      /* input*/ from_img_offset_1054_to_mag_x_pe_3, 
      /* input*/ from_img_offset_28_to_mag_x_pe_3, 
      /* input*/ from_img_offset_30_to_mag_x_pe_3);
  Module10Func(
      /*output*/ from_mag_y_pe_3_to_mag_y_offset_28, 
      /* input*/ from_img_offset_30_to_mag_y_pe_3, 
      /* input*/ from_img_offset_2078_to_mag_y_pe_3, 
      /* input*/ from_img_offset_29_to_mag_y_pe_3, 
      /* input*/ from_img_offset_2077_to_mag_y_pe_3, 
      /* input*/ from_img_offset_28_to_mag_y_pe_3, 
      /* input*/ from_img_offset_2076_to_mag_y_pe_3);
  Module11Func(
      /*output*/ from_mag_x_offset_28_to_mag_pe_3, 
      /* input*/ from_mag_x_pe_3_to_mag_x_offset_28);
  Module12Func(
      /*output*/ from_mag_y_offset_28_to_mag_pe_3, 
      /* input*/ from_mag_y_pe_3_to_mag_y_offset_28);
  Module7Func(
      /*output*/ from_img_offset_2079_to_mag_x_pe_2, 
      /*output*/ from_img_offset_2079_to_mag_x_pe_0, 
      /*output*/ from_img_offset_2079_to_mag_y_pe_2, 
      /*output*/ from_img_offset_2079_to_mag_y_pe_1, 
      /*output*/ from_img_offset_2079_to_mag_y_pe_0, 
      /* input*/ from_img_offset_1055_to_img_offset_2079);
  Module9Func(
      /*output*/ from_mag_x_pe_2_to_mag_x_offset_29, 
      /* input*/ from_img_offset_2077_to_mag_x_pe_2, 
      /* input*/ from_img_offset_2079_to_mag_x_pe_2, 
      /* input*/ from_img_offset_1053_to_mag_x_pe_2, 
      /* input*/ from_img_offset_1055_to_mag_x_pe_2, 
      /* input*/ from_img_offset_29_to_mag_x_pe_2, 
      /* input*/ from_img_offset_31_to_mag_x_pe_2);
  Module10Func(
      /*output*/ from_mag_y_pe_2_to_mag_y_offset_29, 
      /* input*/ from_img_offset_31_to_mag_y_pe_2, 
      /* input*/ from_img_offset_2079_to_mag_y_pe_2, 
      /* input*/ from_img_offset_30_to_mag_y_pe_2, 
      /* input*/ from_img_offset_2078_to_mag_y_pe_2, 
      /* input*/ from_img_offset_29_to_mag_y_pe_2, 
      /* input*/ from_img_offset_2077_to_mag_y_pe_2);
  Module11Func(
      /*output*/ from_mag_x_offset_29_to_mag_pe_2, 
      /* input*/ from_mag_x_pe_2_to_mag_x_offset_29);
  Module12Func(
      /*output*/ from_mag_y_offset_29_to_mag_pe_2, 
      /* input*/ from_mag_y_pe_2_to_mag_y_offset_29);
  Module13Func(
      /*output*/ from_mag_pe_29_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_2_to_mag_pe_29, 
      /* input*/ from_mag_y_offset_2_to_mag_pe_29);
  Module14Func(
      /*output*/ from_img_offset_1056_to_img_offset_2048, 
      /*output*/ from_img_offset_1056_to_mag_x_pe_1, 
      /* input*/ from_img_offset_1024_to_img_offset_1056);
  Module13Func(
      /*output*/ from_mag_pe_28_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_3_to_mag_pe_28, 
      /* input*/ from_mag_y_offset_3_to_mag_pe_28);
  Module14Func(
      /*output*/ from_img_offset_1057_to_img_offset_2049, 
      /*output*/ from_img_offset_1057_to_mag_x_pe_0, 
      /* input*/ from_img_offset_1025_to_img_offset_1057);
  Module13Func(
      /*output*/ from_mag_pe_27_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_4_to_mag_pe_27, 
      /* input*/ from_mag_y_offset_4_to_mag_pe_27);
  Module13Func(
      /*output*/ from_mag_pe_26_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_5_to_mag_pe_26, 
      /* input*/ from_mag_y_offset_5_to_mag_pe_26);
  Module13Func(
      /*output*/ from_mag_pe_25_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_6_to_mag_pe_25, 
      /* input*/ from_mag_y_offset_6_to_mag_pe_25);
  Module13Func(
      /*output*/ from_mag_pe_24_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_7_to_mag_pe_24, 
      /* input*/ from_mag_y_offset_7_to_mag_pe_24);
  Module13Func(
      /*output*/ from_mag_pe_23_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_8_to_mag_pe_23, 
      /* input*/ from_mag_y_offset_8_to_mag_pe_23);
  Module13Func(
      /*output*/ from_mag_pe_22_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_9_to_mag_pe_22, 
      /* input*/ from_mag_y_offset_9_to_mag_pe_22);
  Module13Func(
      /*output*/ from_mag_pe_21_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_10_to_mag_pe_21, 
      /* input*/ from_mag_y_offset_10_to_mag_pe_21);
  Module13Func(
      /*output*/ from_mag_pe_20_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_11_to_mag_pe_20, 
      /* input*/ from_mag_y_offset_11_to_mag_pe_20);
  Module13Func(
      /*output*/ from_mag_pe_19_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_12_to_mag_pe_19, 
      /* input*/ from_mag_y_offset_12_to_mag_pe_19);
  Module13Func(
      /*output*/ from_mag_pe_18_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_13_to_mag_pe_18, 
      /* input*/ from_mag_y_offset_13_to_mag_pe_18);
  Module13Func(
      /*output*/ from_mag_pe_17_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_14_to_mag_pe_17, 
      /* input*/ from_mag_y_offset_14_to_mag_pe_17);
  Module13Func(
      /*output*/ from_mag_pe_16_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_15_to_mag_pe_16, 
      /* input*/ from_mag_y_offset_15_to_mag_pe_16);
  Module13Func(
      /*output*/ from_mag_pe_15_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_16_to_mag_pe_15, 
      /* input*/ from_mag_y_offset_16_to_mag_pe_15);
  Module13Func(
      /*output*/ from_mag_pe_14_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_17_to_mag_pe_14, 
      /* input*/ from_mag_y_offset_17_to_mag_pe_14);
  Module13Func(
      /*output*/ from_mag_pe_13_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_18_to_mag_pe_13, 
      /* input*/ from_mag_y_offset_18_to_mag_pe_13);
  Module13Func(
      /*output*/ from_mag_pe_12_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_19_to_mag_pe_12, 
      /* input*/ from_mag_y_offset_19_to_mag_pe_12);
  Module13Func(
      /*output*/ from_mag_pe_11_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_20_to_mag_pe_11, 
      /* input*/ from_mag_y_offset_20_to_mag_pe_11);
  Module13Func(
      /*output*/ from_mag_pe_10_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_21_to_mag_pe_10, 
      /* input*/ from_mag_y_offset_21_to_mag_pe_10);
  Module13Func(
      /*output*/ from_mag_pe_9_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_22_to_mag_pe_9, 
      /* input*/ from_mag_y_offset_22_to_mag_pe_9);
  Module13Func(
      /*output*/ from_mag_pe_8_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_23_to_mag_pe_8, 
      /* input*/ from_mag_y_offset_23_to_mag_pe_8);
  Module13Func(
      /*output*/ from_mag_pe_7_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_24_to_mag_pe_7, 
      /* input*/ from_mag_y_offset_24_to_mag_pe_7);
  Module13Func(
      /*output*/ from_mag_pe_6_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_25_to_mag_pe_6, 
      /* input*/ from_mag_y_offset_25_to_mag_pe_6);
  Module13Func(
      /*output*/ from_mag_pe_5_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_26_to_mag_pe_5, 
      /* input*/ from_mag_y_offset_26_to_mag_pe_5);
  Module13Func(
      /*output*/ from_mag_pe_4_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_27_to_mag_pe_4, 
      /* input*/ from_mag_y_offset_27_to_mag_pe_4);
  Module13Func(
      /*output*/ from_mag_pe_3_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_28_to_mag_pe_3, 
      /* input*/ from_mag_y_offset_28_to_mag_pe_3);
  Module13Func(
      /*output*/ from_mag_pe_2_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_29_to_mag_pe_2, 
      /* input*/ from_mag_y_offset_29_to_mag_pe_2);
  Module15Func(
      /*output*/ from_img_offset_2048_to_img_offset_2080, 
      /*output*/ from_img_offset_2048_to_mag_x_pe_31, 
      /*output*/ from_img_offset_2048_to_mag_y_pe_31, 
      /* input*/ from_img_offset_1056_to_img_offset_2048);
  Module9Func(
      /*output*/ from_mag_x_pe_31_to_mag_x_offset_0, 
      /* input*/ from_img_offset_2048_to_mag_x_pe_31, 
      /* input*/ from_img_offset_2050_to_mag_x_pe_31, 
      /* input*/ from_img_offset_1024_to_mag_x_pe_31, 
      /* input*/ from_img_offset_1026_to_mag_x_pe_31, 
      /* input*/ from_img_offset_0_to_mag_x_pe_31, 
      /* input*/ from_img_offset_2_to_mag_x_pe_31);
  Module11Func(
      /*output*/ from_mag_x_offset_0_to_mag_pe_31, 
      /* input*/ from_mag_x_pe_31_to_mag_x_offset_0);
  Module16Func(
      /*output*/ from_img_offset_2049_to_img_offset_2081, 
      /*output*/ from_img_offset_2049_to_mag_x_pe_30, 
      /*output*/ from_img_offset_2049_to_mag_y_pe_31, 
      /*output*/ from_img_offset_2049_to_mag_y_pe_30, 
      /* input*/ from_img_offset_1057_to_img_offset_2049);
  Module10Func(
      /*output*/ from_mag_y_pe_31_to_mag_y_offset_0, 
      /* input*/ from_img_offset_2_to_mag_y_pe_31, 
      /* input*/ from_img_offset_2050_to_mag_y_pe_31, 
      /* input*/ from_img_offset_1_to_mag_y_pe_31, 
      /* input*/ from_img_offset_2049_to_mag_y_pe_31, 
      /* input*/ from_img_offset_0_to_mag_y_pe_31, 
      /* input*/ from_img_offset_2048_to_mag_y_pe_31);
  Module10Func(
      /*output*/ from_mag_y_pe_30_to_mag_y_offset_1, 
      /* input*/ from_img_offset_3_to_mag_y_pe_30, 
      /* input*/ from_img_offset_2051_to_mag_y_pe_30, 
      /* input*/ from_img_offset_2_to_mag_y_pe_30, 
      /* input*/ from_img_offset_2050_to_mag_y_pe_30, 
      /* input*/ from_img_offset_1_to_mag_y_pe_30, 
      /* input*/ from_img_offset_2049_to_mag_y_pe_30);
  Module9Func(
      /*output*/ from_mag_x_pe_30_to_mag_x_offset_1, 
      /* input*/ from_img_offset_2049_to_mag_x_pe_30, 
      /* input*/ from_img_offset_2051_to_mag_x_pe_30, 
      /* input*/ from_img_offset_1025_to_mag_x_pe_30, 
      /* input*/ from_img_offset_1027_to_mag_x_pe_30, 
      /* input*/ from_img_offset_1_to_mag_x_pe_30, 
      /* input*/ from_img_offset_3_to_mag_x_pe_30);
  Module12Func(
      /*output*/ from_mag_y_offset_0_to_mag_pe_31, 
      /* input*/ from_mag_y_pe_31_to_mag_y_offset_0);
  Module12Func(
      /*output*/ from_mag_y_offset_1_to_mag_pe_30, 
      /* input*/ from_mag_y_pe_30_to_mag_y_offset_1);
  Module11Func(
      /*output*/ from_mag_x_offset_1_to_mag_pe_30, 
      /* input*/ from_mag_x_pe_30_to_mag_x_offset_1);
  Module13Func(
      /*output*/ from_mag_pe_31_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_0_to_mag_pe_31, 
      /* input*/ from_mag_y_offset_0_to_mag_pe_31);
  Module13Func(
      /*output*/ from_mag_pe_30_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_1_to_mag_pe_30, 
      /* input*/ from_mag_y_offset_1_to_mag_pe_30);
  Module6Func(
      /*output*/ from_img_offset_2080_to_mag_x_pe_1, 
      /*output*/ from_img_offset_2080_to_mag_y_pe_1, 
      /*output*/ from_img_offset_2080_to_mag_y_pe_0, 
      /* input*/ from_img_offset_2048_to_img_offset_2080);
  Module9Func(
      /*output*/ from_mag_x_pe_1_to_mag_x_offset_30, 
      /* input*/ from_img_offset_2078_to_mag_x_pe_1, 
      /* input*/ from_img_offset_2080_to_mag_x_pe_1, 
      /* input*/ from_img_offset_1054_to_mag_x_pe_1, 
      /* input*/ from_img_offset_1056_to_mag_x_pe_1, 
      /* input*/ from_img_offset_30_to_mag_x_pe_1, 
      /* input*/ from_img_offset_32_to_mag_x_pe_1);
  Module10Func(
      /*output*/ from_mag_y_pe_1_to_mag_y_offset_30, 
      /* input*/ from_img_offset_32_to_mag_y_pe_1, 
      /* input*/ from_img_offset_2080_to_mag_y_pe_1, 
      /* input*/ from_img_offset_31_to_mag_y_pe_1, 
      /* input*/ from_img_offset_2079_to_mag_y_pe_1, 
      /* input*/ from_img_offset_30_to_mag_y_pe_1, 
      /* input*/ from_img_offset_2078_to_mag_y_pe_1);
  Module11Func(
      /*output*/ from_mag_x_offset_30_to_mag_pe_1, 
      /* input*/ from_mag_x_pe_1_to_mag_x_offset_30);
  Module12Func(
      /*output*/ from_mag_y_offset_30_to_mag_pe_1, 
      /* input*/ from_mag_y_pe_1_to_mag_y_offset_30);
  Module13Func(
      /*output*/ from_mag_pe_1_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_30_to_mag_pe_1, 
      /* input*/ from_mag_y_offset_30_to_mag_pe_1);
  Module14Func(
      /*output*/ from_img_offset_2081_to_mag_x_pe_0, 
      /*output*/ from_img_offset_2081_to_mag_y_pe_0, 
      /* input*/ from_img_offset_2049_to_img_offset_2081);
  Module9Func(
      /*output*/ from_mag_x_pe_0_to_mag_x_offset_31, 
      /* input*/ from_img_offset_2079_to_mag_x_pe_0, 
      /* input*/ from_img_offset_2081_to_mag_x_pe_0, 
      /* input*/ from_img_offset_1055_to_mag_x_pe_0, 
      /* input*/ from_img_offset_1057_to_mag_x_pe_0, 
      /* input*/ from_img_offset_31_to_mag_x_pe_0, 
      /* input*/ from_img_offset_33_to_mag_x_pe_0);
  Module10Func(
      /*output*/ from_mag_y_pe_0_to_mag_y_offset_31, 
      /* input*/ from_img_offset_33_to_mag_y_pe_0, 
      /* input*/ from_img_offset_2081_to_mag_y_pe_0, 
      /* input*/ from_img_offset_32_to_mag_y_pe_0, 
      /* input*/ from_img_offset_2080_to_mag_y_pe_0, 
      /* input*/ from_img_offset_31_to_mag_y_pe_0, 
      /* input*/ from_img_offset_2079_to_mag_y_pe_0);
  Module11Func(
      /*output*/ from_mag_x_offset_31_to_mag_pe_0, 
      /* input*/ from_mag_x_pe_0_to_mag_x_offset_31);
  Module12Func(
      /*output*/ from_mag_y_offset_31_to_mag_pe_0, 
      /* input*/ from_mag_y_pe_0_to_mag_y_offset_31);
  Module13Func(
      /*output*/ from_mag_pe_0_to_mag_bank_1, 
      /* input*/ from_mag_x_offset_31_to_mag_pe_0, 
      /* input*/ from_mag_y_offset_31_to_mag_pe_0);
  Module17Func(
      /*output*/ bank_1_mag_buf, 
      /* input*/ from_mag_pe_29_to_mag_bank_1, 
      /* input*/ from_mag_pe_28_to_mag_bank_1, 
      /* input*/ from_mag_pe_27_to_mag_bank_1, 
      /* input*/ from_mag_pe_26_to_mag_bank_1, 
      /* input*/ from_mag_pe_25_to_mag_bank_1, 
      /* input*/ from_mag_pe_24_to_mag_bank_1, 
      /* input*/ from_mag_pe_23_to_mag_bank_1, 
      /* input*/ from_mag_pe_22_to_mag_bank_1, 
      /* input*/ from_mag_pe_21_to_mag_bank_1, 
      /* input*/ from_mag_pe_20_to_mag_bank_1, 
      /* input*/ from_mag_pe_19_to_mag_bank_1, 
      /* input*/ from_mag_pe_18_to_mag_bank_1, 
      /* input*/ from_mag_pe_17_to_mag_bank_1, 
      /* input*/ from_mag_pe_16_to_mag_bank_1, 
      /* input*/ from_mag_pe_15_to_mag_bank_1, 
      /* input*/ from_mag_pe_14_to_mag_bank_1, 
      /* input*/ from_mag_pe_13_to_mag_bank_1, 
      /* input*/ from_mag_pe_12_to_mag_bank_1, 
      /* input*/ from_mag_pe_11_to_mag_bank_1, 
      /* input*/ from_mag_pe_10_to_mag_bank_1, 
      /* input*/ from_mag_pe_9_to_mag_bank_1, 
      /* input*/ from_mag_pe_8_to_mag_bank_1, 
      /* input*/ from_mag_pe_7_to_mag_bank_1, 
      /* input*/ from_mag_pe_6_to_mag_bank_1, 
      /* input*/ from_mag_pe_5_to_mag_bank_1, 
      /* input*/ from_mag_pe_4_to_mag_bank_1, 
      /* input*/ from_mag_pe_3_to_mag_bank_1, 
      /* input*/ from_mag_pe_2_to_mag_bank_1, 
      /* input*/ from_mag_pe_31_to_mag_bank_1, 
      /* input*/ from_mag_pe_30_to_mag_bank_1, 
      /* input*/ from_mag_pe_1_to_mag_bank_1, 
      /* input*/ from_mag_pe_0_to_mag_bank_1);
  BurstWrite(bank_1_mag, bank_1_mag_buf, coalesced_data_num);
}

}  // extern "C"
