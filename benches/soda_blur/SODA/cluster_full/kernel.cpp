// this file can be generated from the following SODA DSL
/*
kernel: blur
burst width: 512
iterate: 1
unroll factor: 32
input dram 0 uint16: input(2000, *)
local uint16: blur_x(0, 0) = (input(0, 0) + input(0, 1) + input(0, 2)) / 3
output dram 1 uint16: blur_y(0, 0) = (blur_x(0, 0) + blur_x(1, 0) + blur_x(2, 0)) / 3
border: ignore
cluster: full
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

struct __attribute__((packed)) haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t {
  uint16_t val_0;
  uint16_t val_1;
  uint16_t val_2;
  uint16_t val_3;
  uint16_t val_4;
  uint16_t val_5;
  uint16_t val_6;
  uint16_t val_7;
  uint16_t val_8;
  uint16_t val_9;
  uint16_t val_10;
  uint16_t val_11;
  uint16_t val_12;
  uint16_t val_13;
  uint16_t val_14;
  uint16_t val_15;
  uint16_t val_16;
  uint16_t val_17;
  uint16_t val_18;
  uint16_t val_19;
  uint16_t val_20;
  uint16_t val_21;
  uint16_t val_22;
  uint16_t val_23;
  uint16_t val_24;
  uint16_t val_25;
  uint16_t val_26;
  uint16_t val_27;
  uint16_t val_28;
  uint16_t val_29;
  uint16_t val_30;
  uint16_t val_31;
};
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
  /*output*/ hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<ap_uint<512>>>& dram_input_bank_0_fifo)
{
#pragma HLS aggregate bit variable = dram_input_bank_0_fifo
#pragma HLS aggregate bit variable = fifo_st_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_0:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!dram_input_bank_0_fifo.empty())
    {
      ap_uint<512> dram_input_bank_0_buf;
      const bool dram_input_bank_0_buf_enable = ReadData(dram_input_bank_0_buf, dram_input_bank_0_fifo);
      const bool enabled = dram_input_bank_0_buf_enable;
      enable = enabled;
      WriteData(fifo_st_0, {Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(511, 496))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(495, 480))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(479, 464))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(463, 448))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(447, 432))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(431, 416))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(415, 400))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(399, 384))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(383, 368))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(367, 352))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(351, 336))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(335, 320))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(319, 304))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(303, 288))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(287, 272))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(271, 256))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(255, 240))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(239, 224))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(223, 208))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(207, 192))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(191, 176))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(175, 160))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(159, 144))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(143, 128))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(127, 112))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(111, 96))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(95, 80))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(79, 64))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(63, 48))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(47, 32))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(31, 16))), Reinterpret<uint16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(15, 0)))}, enabled);
    } // if not empty
  } // for module_0
} // Module0Func

void Module1Func(
  /*output*/ hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<5> ptr_delay_32 = 0;
  ap_uint<1> ptr_delay_1 = 0;
  uint16_t let_0_delayed_32_buf[32];
  uint16_t let_2_delayed_32_buf[32];
  uint16_t let_4_delayed_32_buf[32];
  uint16_t let_6_delayed_32_buf[32];
  uint16_t let_8_delayed_32_buf[32];
  uint16_t let_10_delayed_32_buf[32];
  uint16_t let_12_delayed_32_buf[32];
  uint16_t let_14_delayed_32_buf[32];
  uint16_t let_16_delayed_32_buf[32];
  uint16_t let_18_delayed_32_buf[32];
  uint16_t let_20_delayed_32_buf[32];
  uint16_t let_22_delayed_32_buf[32];
  uint16_t let_24_delayed_32_buf[32];
  uint16_t let_26_delayed_32_buf[32];
  uint16_t let_28_delayed_32_buf[32];
  uint16_t let_30_delayed_32_buf[32];
  uint16_t let_32_delayed_32_buf[32];
  uint16_t let_34_delayed_32_buf[32];
  uint16_t let_36_delayed_32_buf[32];
  uint16_t let_38_delayed_32_buf[32];
  uint16_t let_40_delayed_32_buf[32];
  uint16_t let_42_delayed_32_buf[32];
  uint16_t let_44_delayed_32_buf[32];
  uint16_t let_46_delayed_32_buf[32];
  uint16_t let_48_delayed_32_buf[32];
  uint16_t let_50_delayed_32_buf[32];
  uint16_t let_52_delayed_32_buf[32];
  uint16_t let_54_delayed_32_buf[32];
  uint16_t let_56_delayed_32_buf[32];
  uint16_t let_58_delayed_32_buf[32];
  uint16_t let_60_delayed_32_buf[32];
  uint16_t let_62_delayed_32_buf[32];
  uint16_t let_65_delayed_32_buf[32];
  uint16_t let_68_delayed_32_buf[32];
  uint16_t let_71_delayed_32_buf[32];
  uint16_t let_74_delayed_32_buf[32];
  uint16_t let_77_delayed_32_buf[32];
  uint16_t let_80_delayed_32_buf[32];
  uint16_t let_83_delayed_32_buf[32];
  uint16_t let_86_delayed_32_buf[32];
  uint16_t let_89_delayed_32_buf[32];
  uint16_t let_92_delayed_32_buf[32];
  uint16_t let_95_delayed_32_buf[32];
  uint16_t let_98_delayed_32_buf[32];
  uint16_t let_101_delayed_32_buf[32];
  uint16_t let_104_delayed_32_buf[32];
  uint16_t let_107_delayed_32_buf[32];
  uint16_t let_110_delayed_32_buf[32];
  uint16_t let_113_delayed_32_buf[32];
  uint16_t let_116_delayed_32_buf[32];
  uint16_t let_119_delayed_32_buf[32];
  uint16_t let_122_delayed_32_buf[32];
  uint16_t let_125_delayed_32_buf[32];
  uint16_t let_128_delayed_32_buf[32];
  uint16_t let_131_delayed_32_buf[32];
  uint16_t let_134_delayed_32_buf[32];
  uint16_t let_137_delayed_32_buf[32];
  uint16_t let_140_delayed_32_buf[32];
  uint16_t let_143_delayed_32_buf[32];
  uint16_t let_146_delayed_32_buf[32];
  uint16_t let_149_delayed_32_buf[32];
  uint16_t let_152_delayed_32_buf[32];
  uint16_t let_155_delayed_32_buf[32];
  uint16_t let_158_delayed_32_buf[32];
  uint16_t let_163_delayed_1_buf[1];
  uint16_t let_168_delayed_1_buf[1];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = let_0_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_2_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_4_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_6_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_8_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_10_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_12_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_14_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_16_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_18_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_20_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_22_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_24_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_26_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_28_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_30_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_32_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_34_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_36_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_38_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_40_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_42_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_44_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_46_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_48_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_50_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_52_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_54_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_56_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_58_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_60_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_62_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_65_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_68_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_71_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_74_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_77_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_80_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_83_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_86_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_89_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_92_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_95_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_98_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_101_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_104_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_107_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_110_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_113_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_116_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_119_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_122_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_125_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_128_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_131_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_134_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_137_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_140_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_143_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_146_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_149_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_152_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_155_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_158_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_163_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_168_delayed_1_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_1:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = let_0_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_2_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_4_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_6_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_8_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_10_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_12_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_14_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_16_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_18_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_20_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_22_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_24_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_26_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_28_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_30_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_32_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_34_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_36_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_38_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_40_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_42_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_44_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_46_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_48_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_50_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_52_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_54_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_56_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_58_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_60_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_62_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_65_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_68_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_71_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_74_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_77_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_80_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_83_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_86_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_89_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_92_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_95_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_98_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_101_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_104_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_107_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_110_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_113_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_116_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_119_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_122_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_125_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_128_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_131_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_134_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_137_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_140_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_143_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_146_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_149_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_152_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_155_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_158_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_163_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_168_delayed_1_buf distance = 1
    if (!fifo_ld_0.empty())
    {
      haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const uint16_t let_0_delayed_32 = let_0_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_2_delayed_32 = let_2_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_4_delayed_32 = let_4_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_6_delayed_32 = let_6_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_8_delayed_32 = let_8_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_10_delayed_32 = let_10_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_12_delayed_32 = let_12_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_14_delayed_32 = let_14_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_16_delayed_32 = let_16_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_18_delayed_32 = let_18_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_20_delayed_32 = let_20_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_22_delayed_32 = let_22_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_24_delayed_32 = let_24_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_26_delayed_32 = let_26_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_28_delayed_32 = let_28_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_30_delayed_32 = let_30_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_32_delayed_32 = let_32_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_34_delayed_32 = let_34_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_36_delayed_32 = let_36_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_38_delayed_32 = let_38_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_40_delayed_32 = let_40_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_42_delayed_32 = let_42_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_44_delayed_32 = let_44_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_46_delayed_32 = let_46_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_48_delayed_32 = let_48_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_50_delayed_32 = let_50_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_52_delayed_32 = let_52_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_54_delayed_32 = let_54_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_56_delayed_32 = let_56_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_58_delayed_32 = let_58_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_60_delayed_32 = let_60_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_62_delayed_32 = let_62_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_65_delayed_32 = let_65_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_68_delayed_32 = let_68_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_71_delayed_32 = let_71_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_74_delayed_32 = let_74_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_77_delayed_32 = let_77_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_80_delayed_32 = let_80_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_83_delayed_32 = let_83_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_86_delayed_32 = let_86_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_89_delayed_32 = let_89_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_92_delayed_32 = let_92_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_95_delayed_32 = let_95_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_98_delayed_32 = let_98_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_101_delayed_32 = let_101_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_104_delayed_32 = let_104_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_107_delayed_32 = let_107_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_110_delayed_32 = let_110_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_113_delayed_32 = let_113_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_116_delayed_32 = let_116_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_119_delayed_32 = let_119_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_122_delayed_32 = let_122_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_125_delayed_32 = let_125_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_128_delayed_32 = let_128_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_131_delayed_32 = let_131_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_134_delayed_32 = let_134_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_137_delayed_32 = let_137_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_140_delayed_32 = let_140_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_143_delayed_32 = let_143_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_146_delayed_32 = let_146_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_149_delayed_32 = let_149_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_152_delayed_32 = let_152_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_155_delayed_32 = let_155_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_158_delayed_32 = let_158_delayed_32_buf[ptr_delay_32];;
      const uint16_t let_163_delayed_1 = let_163_delayed_1_buf[ptr_delay_1];;
      const uint16_t let_168_delayed_1 = let_168_delayed_1_buf[ptr_delay_1];;
      const uint16_t let_0 = fifo_ref_0.val_0;
      const uint16_t let_1 = fifo_ref_0.val_0;
      const uint16_t let_2 = fifo_ref_0.val_1;
      const uint16_t let_3 = fifo_ref_0.val_1;
      const uint16_t let_4 = fifo_ref_0.val_2;
      const uint16_t let_5 = fifo_ref_0.val_2;
      const uint16_t let_6 = fifo_ref_0.val_3;
      const uint16_t let_7 = fifo_ref_0.val_3;
      const uint16_t let_8 = fifo_ref_0.val_4;
      const uint16_t let_9 = fifo_ref_0.val_4;
      const uint16_t let_10 = fifo_ref_0.val_5;
      const uint16_t let_11 = fifo_ref_0.val_5;
      const uint16_t let_12 = fifo_ref_0.val_6;
      const uint16_t let_13 = fifo_ref_0.val_6;
      const uint16_t let_14 = fifo_ref_0.val_7;
      const uint16_t let_15 = fifo_ref_0.val_7;
      const uint16_t let_16 = fifo_ref_0.val_8;
      const uint16_t let_17 = fifo_ref_0.val_8;
      const uint16_t let_18 = fifo_ref_0.val_9;
      const uint16_t let_19 = fifo_ref_0.val_9;
      const uint16_t let_20 = fifo_ref_0.val_10;
      const uint16_t let_21 = fifo_ref_0.val_10;
      const uint16_t let_22 = fifo_ref_0.val_11;
      const uint16_t let_23 = fifo_ref_0.val_11;
      const uint16_t let_24 = fifo_ref_0.val_12;
      const uint16_t let_25 = fifo_ref_0.val_12;
      const uint16_t let_26 = fifo_ref_0.val_13;
      const uint16_t let_27 = fifo_ref_0.val_13;
      const uint16_t let_28 = fifo_ref_0.val_14;
      const uint16_t let_29 = fifo_ref_0.val_14;
      const uint16_t let_30 = fifo_ref_0.val_15;
      const uint16_t let_31 = fifo_ref_0.val_15;
      const uint16_t let_32 = fifo_ref_0.val_16;
      const uint16_t let_33 = fifo_ref_0.val_16;
      const uint16_t let_34 = fifo_ref_0.val_17;
      const uint16_t let_35 = fifo_ref_0.val_17;
      const uint16_t let_36 = fifo_ref_0.val_18;
      const uint16_t let_37 = fifo_ref_0.val_18;
      const uint16_t let_38 = fifo_ref_0.val_19;
      const uint16_t let_39 = fifo_ref_0.val_19;
      const uint16_t let_40 = fifo_ref_0.val_20;
      const uint16_t let_41 = fifo_ref_0.val_20;
      const uint16_t let_42 = fifo_ref_0.val_21;
      const uint16_t let_43 = fifo_ref_0.val_21;
      const uint16_t let_44 = fifo_ref_0.val_22;
      const uint16_t let_45 = fifo_ref_0.val_22;
      const uint16_t let_46 = fifo_ref_0.val_23;
      const uint16_t let_47 = fifo_ref_0.val_23;
      const uint16_t let_48 = fifo_ref_0.val_24;
      const uint16_t let_49 = fifo_ref_0.val_24;
      const uint16_t let_50 = fifo_ref_0.val_25;
      const uint16_t let_51 = fifo_ref_0.val_25;
      const uint16_t let_52 = fifo_ref_0.val_26;
      const uint16_t let_53 = fifo_ref_0.val_26;
      const uint16_t let_54 = fifo_ref_0.val_27;
      const uint16_t let_55 = fifo_ref_0.val_27;
      const uint16_t let_56 = fifo_ref_0.val_28;
      const uint16_t let_57 = fifo_ref_0.val_28;
      const uint16_t let_58 = fifo_ref_0.val_29;
      const uint16_t let_59 = fifo_ref_0.val_29;
      const uint16_t let_60 = fifo_ref_0.val_30;
      const uint16_t let_61 = fifo_ref_0.val_30;
      const uint16_t let_62 = fifo_ref_0.val_31;
      const uint16_t let_63 = fifo_ref_0.val_31;
      const uint16_t let_64 = let_0_delayed_32;
      const uint16_t let_65 = let_64;
      const uint16_t let_66 = let_64;
      const uint16_t let_67 = let_2_delayed_32;
      const uint16_t let_68 = let_67;
      const uint16_t let_69 = let_67;
      const uint16_t let_70 = let_4_delayed_32;
      const uint16_t let_71 = let_70;
      const uint16_t let_72 = let_70;
      const uint16_t let_73 = let_6_delayed_32;
      const uint16_t let_74 = let_73;
      const uint16_t let_75 = let_73;
      const uint16_t let_76 = let_8_delayed_32;
      const uint16_t let_77 = let_76;
      const uint16_t let_78 = let_76;
      const uint16_t let_79 = let_10_delayed_32;
      const uint16_t let_80 = let_79;
      const uint16_t let_81 = let_79;
      const uint16_t let_82 = let_12_delayed_32;
      const uint16_t let_83 = let_82;
      const uint16_t let_84 = let_82;
      const uint16_t let_85 = let_14_delayed_32;
      const uint16_t let_86 = let_85;
      const uint16_t let_87 = let_85;
      const uint16_t let_88 = let_16_delayed_32;
      const uint16_t let_89 = let_88;
      const uint16_t let_90 = let_88;
      const uint16_t let_91 = let_18_delayed_32;
      const uint16_t let_92 = let_91;
      const uint16_t let_93 = let_91;
      const uint16_t let_94 = let_20_delayed_32;
      const uint16_t let_95 = let_94;
      const uint16_t let_96 = let_94;
      const uint16_t let_97 = let_22_delayed_32;
      const uint16_t let_98 = let_97;
      const uint16_t let_99 = let_97;
      const uint16_t let_100 = let_24_delayed_32;
      const uint16_t let_101 = let_100;
      const uint16_t let_102 = let_100;
      const uint16_t let_103 = let_26_delayed_32;
      const uint16_t let_104 = let_103;
      const uint16_t let_105 = let_103;
      const uint16_t let_106 = let_28_delayed_32;
      const uint16_t let_107 = let_106;
      const uint16_t let_108 = let_106;
      const uint16_t let_109 = let_30_delayed_32;
      const uint16_t let_110 = let_109;
      const uint16_t let_111 = let_109;
      const uint16_t let_112 = let_32_delayed_32;
      const uint16_t let_113 = let_112;
      const uint16_t let_114 = let_112;
      const uint16_t let_115 = let_34_delayed_32;
      const uint16_t let_116 = let_115;
      const uint16_t let_117 = let_115;
      const uint16_t let_118 = let_36_delayed_32;
      const uint16_t let_119 = let_118;
      const uint16_t let_120 = let_118;
      const uint16_t let_121 = let_38_delayed_32;
      const uint16_t let_122 = let_121;
      const uint16_t let_123 = let_121;
      const uint16_t let_124 = let_40_delayed_32;
      const uint16_t let_125 = let_124;
      const uint16_t let_126 = let_124;
      const uint16_t let_127 = let_42_delayed_32;
      const uint16_t let_128 = let_127;
      const uint16_t let_129 = let_127;
      const uint16_t let_130 = let_44_delayed_32;
      const uint16_t let_131 = let_130;
      const uint16_t let_132 = let_130;
      const uint16_t let_133 = let_46_delayed_32;
      const uint16_t let_134 = let_133;
      const uint16_t let_135 = let_133;
      const uint16_t let_136 = let_48_delayed_32;
      const uint16_t let_137 = let_136;
      const uint16_t let_138 = let_136;
      const uint16_t let_139 = let_50_delayed_32;
      const uint16_t let_140 = let_139;
      const uint16_t let_141 = let_139;
      const uint16_t let_142 = let_52_delayed_32;
      const uint16_t let_143 = let_142;
      const uint16_t let_144 = let_142;
      const uint16_t let_145 = let_54_delayed_32;
      const uint16_t let_146 = let_145;
      const uint16_t let_147 = let_145;
      const uint16_t let_148 = let_56_delayed_32;
      const uint16_t let_149 = let_148;
      const uint16_t let_150 = let_148;
      const uint16_t let_151 = let_58_delayed_32;
      const uint16_t let_152 = let_151;
      const uint16_t let_153 = let_151;
      const uint16_t let_154 = let_60_delayed_32;
      const uint16_t let_155 = let_154;
      const uint16_t let_156 = let_154;
      const uint16_t let_157 = let_62_delayed_32;
      const uint16_t let_158 = let_157;
      const uint16_t let_159 = let_157;
      const uint16_t let_160 = let_65_delayed_32;
      const uint16_t let_161 = let_160;
      const uint16_t let_162 = (uint16_t)((let_161 + let_66 + let_1) / 3);
      const uint16_t let_163 = let_162;
      const uint16_t let_164 = let_162;
      const uint16_t let_165 = let_68_delayed_32;
      const uint16_t let_166 = let_165;
      const uint16_t let_167 = (uint16_t)((let_166 + let_69 + let_3) / 3);
      const uint16_t let_168 = let_167;
      const uint16_t let_169 = let_167;
      const uint16_t let_170 = let_167;
      const uint16_t let_171 = let_71_delayed_32;
      const uint16_t let_172 = let_171;
      const uint16_t let_173 = (uint16_t)((let_172 + let_72 + let_5) / 3);
      const uint16_t let_174 = let_173;
      const uint16_t let_175 = let_173;
      const uint16_t let_176 = let_173;
      const uint16_t let_177 = let_74_delayed_32;
      const uint16_t let_178 = let_177;
      const uint16_t let_179 = (uint16_t)((let_178 + let_75 + let_7) / 3);
      const uint16_t let_180 = let_179;
      const uint16_t let_181 = let_179;
      const uint16_t let_182 = let_179;
      const uint16_t let_183 = let_77_delayed_32;
      const uint16_t let_184 = let_183;
      const uint16_t let_185 = (uint16_t)((let_184 + let_78 + let_9) / 3);
      const uint16_t let_186 = let_185;
      const uint16_t let_187 = let_185;
      const uint16_t let_188 = let_185;
      const uint16_t let_189 = let_80_delayed_32;
      const uint16_t let_190 = let_189;
      const uint16_t let_191 = (uint16_t)((let_190 + let_81 + let_11) / 3);
      const uint16_t let_192 = let_191;
      const uint16_t let_193 = let_191;
      const uint16_t let_194 = let_191;
      const uint16_t let_195 = let_83_delayed_32;
      const uint16_t let_196 = let_195;
      const uint16_t let_197 = (uint16_t)((let_196 + let_84 + let_13) / 3);
      const uint16_t let_198 = let_197;
      const uint16_t let_199 = let_197;
      const uint16_t let_200 = let_197;
      const uint16_t let_201 = let_86_delayed_32;
      const uint16_t let_202 = let_201;
      const uint16_t let_203 = (uint16_t)((let_202 + let_87 + let_15) / 3);
      const uint16_t let_204 = let_203;
      const uint16_t let_205 = let_203;
      const uint16_t let_206 = let_203;
      const uint16_t let_207 = let_89_delayed_32;
      const uint16_t let_208 = let_207;
      const uint16_t let_209 = (uint16_t)((let_208 + let_90 + let_17) / 3);
      const uint16_t let_210 = let_209;
      const uint16_t let_211 = let_209;
      const uint16_t let_212 = let_209;
      const uint16_t let_213 = let_92_delayed_32;
      const uint16_t let_214 = let_213;
      const uint16_t let_215 = (uint16_t)((let_214 + let_93 + let_19) / 3);
      const uint16_t let_216 = let_215;
      const uint16_t let_217 = let_215;
      const uint16_t let_218 = let_215;
      const uint16_t let_219 = let_95_delayed_32;
      const uint16_t let_220 = let_219;
      const uint16_t let_221 = (uint16_t)((let_220 + let_96 + let_21) / 3);
      const uint16_t let_222 = let_221;
      const uint16_t let_223 = let_221;
      const uint16_t let_224 = let_221;
      const uint16_t let_225 = let_98_delayed_32;
      const uint16_t let_226 = let_225;
      const uint16_t let_227 = (uint16_t)((let_226 + let_99 + let_23) / 3);
      const uint16_t let_228 = let_227;
      const uint16_t let_229 = let_227;
      const uint16_t let_230 = let_227;
      const uint16_t let_231 = let_101_delayed_32;
      const uint16_t let_232 = let_231;
      const uint16_t let_233 = (uint16_t)((let_232 + let_102 + let_25) / 3);
      const uint16_t let_234 = let_233;
      const uint16_t let_235 = let_233;
      const uint16_t let_236 = let_233;
      const uint16_t let_237 = let_104_delayed_32;
      const uint16_t let_238 = let_237;
      const uint16_t let_239 = (uint16_t)((let_238 + let_105 + let_27) / 3);
      const uint16_t let_240 = let_239;
      const uint16_t let_241 = let_239;
      const uint16_t let_242 = let_239;
      const uint16_t let_243 = let_107_delayed_32;
      const uint16_t let_244 = let_243;
      const uint16_t let_245 = (uint16_t)((let_244 + let_108 + let_29) / 3);
      const uint16_t let_246 = let_245;
      const uint16_t let_247 = let_245;
      const uint16_t let_248 = let_245;
      const uint16_t let_249 = let_110_delayed_32;
      const uint16_t let_250 = let_249;
      const uint16_t let_251 = (uint16_t)((let_250 + let_111 + let_31) / 3);
      const uint16_t let_252 = let_251;
      const uint16_t let_253 = let_251;
      const uint16_t let_254 = let_251;
      const uint16_t let_255 = let_113_delayed_32;
      const uint16_t let_256 = let_255;
      const uint16_t let_257 = (uint16_t)((let_256 + let_114 + let_33) / 3);
      const uint16_t let_258 = let_257;
      const uint16_t let_259 = let_257;
      const uint16_t let_260 = let_257;
      const uint16_t let_261 = let_116_delayed_32;
      const uint16_t let_262 = let_261;
      const uint16_t let_263 = (uint16_t)((let_262 + let_117 + let_35) / 3);
      const uint16_t let_264 = let_263;
      const uint16_t let_265 = let_263;
      const uint16_t let_266 = let_263;
      const uint16_t let_267 = let_119_delayed_32;
      const uint16_t let_268 = let_267;
      const uint16_t let_269 = (uint16_t)((let_268 + let_120 + let_37) / 3);
      const uint16_t let_270 = let_269;
      const uint16_t let_271 = let_269;
      const uint16_t let_272 = let_269;
      const uint16_t let_273 = let_122_delayed_32;
      const uint16_t let_274 = let_273;
      const uint16_t let_275 = (uint16_t)((let_274 + let_123 + let_39) / 3);
      const uint16_t let_276 = let_275;
      const uint16_t let_277 = let_275;
      const uint16_t let_278 = let_275;
      const uint16_t let_279 = let_125_delayed_32;
      const uint16_t let_280 = let_279;
      const uint16_t let_281 = (uint16_t)((let_280 + let_126 + let_41) / 3);
      const uint16_t let_282 = let_281;
      const uint16_t let_283 = let_281;
      const uint16_t let_284 = let_281;
      const uint16_t let_285 = let_128_delayed_32;
      const uint16_t let_286 = let_285;
      const uint16_t let_287 = (uint16_t)((let_286 + let_129 + let_43) / 3);
      const uint16_t let_288 = let_287;
      const uint16_t let_289 = let_287;
      const uint16_t let_290 = let_287;
      const uint16_t let_291 = let_131_delayed_32;
      const uint16_t let_292 = let_291;
      const uint16_t let_293 = (uint16_t)((let_292 + let_132 + let_45) / 3);
      const uint16_t let_294 = let_293;
      const uint16_t let_295 = let_293;
      const uint16_t let_296 = let_293;
      const uint16_t let_297 = let_134_delayed_32;
      const uint16_t let_298 = let_297;
      const uint16_t let_299 = (uint16_t)((let_298 + let_135 + let_47) / 3);
      const uint16_t let_300 = let_299;
      const uint16_t let_301 = let_299;
      const uint16_t let_302 = let_299;
      const uint16_t let_303 = let_137_delayed_32;
      const uint16_t let_304 = let_303;
      const uint16_t let_305 = (uint16_t)((let_304 + let_138 + let_49) / 3);
      const uint16_t let_306 = let_305;
      const uint16_t let_307 = let_305;
      const uint16_t let_308 = let_305;
      const uint16_t let_309 = let_140_delayed_32;
      const uint16_t let_310 = let_309;
      const uint16_t let_311 = (uint16_t)((let_310 + let_141 + let_51) / 3);
      const uint16_t let_312 = let_311;
      const uint16_t let_313 = let_311;
      const uint16_t let_314 = let_311;
      const uint16_t let_315 = let_143_delayed_32;
      const uint16_t let_316 = let_315;
      const uint16_t let_317 = (uint16_t)((let_316 + let_144 + let_53) / 3);
      const uint16_t let_318 = let_317;
      const uint16_t let_319 = let_317;
      const uint16_t let_320 = let_317;
      const uint16_t let_321 = let_146_delayed_32;
      const uint16_t let_322 = let_321;
      const uint16_t let_323 = (uint16_t)((let_322 + let_147 + let_55) / 3);
      const uint16_t let_324 = let_323;
      const uint16_t let_325 = let_323;
      const uint16_t let_326 = let_323;
      const uint16_t let_327 = let_149_delayed_32;
      const uint16_t let_328 = let_327;
      const uint16_t let_329 = (uint16_t)((let_328 + let_150 + let_57) / 3);
      const uint16_t let_330 = let_329;
      const uint16_t let_331 = let_329;
      const uint16_t let_332 = let_329;
      const uint16_t let_333 = let_152_delayed_32;
      const uint16_t let_334 = let_333;
      const uint16_t let_335 = (uint16_t)((let_334 + let_153 + let_59) / 3);
      const uint16_t let_336 = let_335;
      const uint16_t let_337 = let_335;
      const uint16_t let_338 = let_335;
      const uint16_t let_339 = let_155_delayed_32;
      const uint16_t let_340 = let_339;
      const uint16_t let_341 = (uint16_t)((let_340 + let_156 + let_61) / 3);
      const uint16_t let_342 = let_341;
      const uint16_t let_343 = let_341;
      const uint16_t let_344 = let_341;
      const uint16_t let_345 = let_158_delayed_32;
      const uint16_t let_346 = let_345;
      const uint16_t let_347 = (uint16_t)((let_346 + let_159 + let_63) / 3);
      const uint16_t let_348 = let_347;
      const uint16_t let_349 = let_347;
      const uint16_t let_350 = let_347;
      const uint16_t let_351 = let_163_delayed_1;
      const uint16_t let_352 = let_351;
      const uint16_t let_353 = let_351;
      const uint16_t let_354 = let_168_delayed_1;
      const uint16_t let_355 = let_354;
      WriteData(fifo_st_0, haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t({(uint16_t)((let_174 + let_169 + let_164) / 3), (uint16_t)((let_180 + let_175 + let_170) / 3), (uint16_t)((let_186 + let_181 + let_176) / 3), (uint16_t)((let_192 + let_187 + let_182) / 3), (uint16_t)((let_198 + let_193 + let_188) / 3), (uint16_t)((let_204 + let_199 + let_194) / 3), (uint16_t)((let_210 + let_205 + let_200) / 3), (uint16_t)((let_216 + let_211 + let_206) / 3), (uint16_t)((let_222 + let_217 + let_212) / 3), (uint16_t)((let_228 + let_223 + let_218) / 3), (uint16_t)((let_234 + let_229 + let_224) / 3), (uint16_t)((let_240 + let_235 + let_230) / 3), (uint16_t)((let_246 + let_241 + let_236) / 3), (uint16_t)((let_252 + let_247 + let_242) / 3), (uint16_t)((let_258 + let_253 + let_248) / 3), (uint16_t)((let_264 + let_259 + let_254) / 3), (uint16_t)((let_270 + let_265 + let_260) / 3), (uint16_t)((let_276 + let_271 + let_266) / 3), (uint16_t)((let_282 + let_277 + let_272) / 3), (uint16_t)((let_288 + let_283 + let_278) / 3), (uint16_t)((let_294 + let_289 + let_284) / 3), (uint16_t)((let_300 + let_295 + let_290) / 3), (uint16_t)((let_306 + let_301 + let_296) / 3), (uint16_t)((let_312 + let_307 + let_302) / 3), (uint16_t)((let_318 + let_313 + let_308) / 3), (uint16_t)((let_324 + let_319 + let_314) / 3), (uint16_t)((let_330 + let_325 + let_320) / 3), (uint16_t)((let_336 + let_331 + let_326) / 3), (uint16_t)((let_342 + let_337 + let_332) / 3), (uint16_t)((let_348 + let_343 + let_338) / 3), (uint16_t)((let_352 + let_349 + let_344) / 3), (uint16_t)((let_355 + let_353 + let_350) / 3)}), enabled);
      let_0_delayed_32_buf[ptr_delay_32] = let_0;
      let_2_delayed_32_buf[ptr_delay_32] = let_2;
      let_4_delayed_32_buf[ptr_delay_32] = let_4;
      let_6_delayed_32_buf[ptr_delay_32] = let_6;
      let_8_delayed_32_buf[ptr_delay_32] = let_8;
      let_10_delayed_32_buf[ptr_delay_32] = let_10;
      let_12_delayed_32_buf[ptr_delay_32] = let_12;
      let_14_delayed_32_buf[ptr_delay_32] = let_14;
      let_16_delayed_32_buf[ptr_delay_32] = let_16;
      let_18_delayed_32_buf[ptr_delay_32] = let_18;
      let_20_delayed_32_buf[ptr_delay_32] = let_20;
      let_22_delayed_32_buf[ptr_delay_32] = let_22;
      let_24_delayed_32_buf[ptr_delay_32] = let_24;
      let_26_delayed_32_buf[ptr_delay_32] = let_26;
      let_28_delayed_32_buf[ptr_delay_32] = let_28;
      let_30_delayed_32_buf[ptr_delay_32] = let_30;
      let_32_delayed_32_buf[ptr_delay_32] = let_32;
      let_34_delayed_32_buf[ptr_delay_32] = let_34;
      let_36_delayed_32_buf[ptr_delay_32] = let_36;
      let_38_delayed_32_buf[ptr_delay_32] = let_38;
      let_40_delayed_32_buf[ptr_delay_32] = let_40;
      let_42_delayed_32_buf[ptr_delay_32] = let_42;
      let_44_delayed_32_buf[ptr_delay_32] = let_44;
      let_46_delayed_32_buf[ptr_delay_32] = let_46;
      let_48_delayed_32_buf[ptr_delay_32] = let_48;
      let_50_delayed_32_buf[ptr_delay_32] = let_50;
      let_52_delayed_32_buf[ptr_delay_32] = let_52;
      let_54_delayed_32_buf[ptr_delay_32] = let_54;
      let_56_delayed_32_buf[ptr_delay_32] = let_56;
      let_58_delayed_32_buf[ptr_delay_32] = let_58;
      let_60_delayed_32_buf[ptr_delay_32] = let_60;
      let_62_delayed_32_buf[ptr_delay_32] = let_62;
      let_65_delayed_32_buf[ptr_delay_32] = let_65;
      let_68_delayed_32_buf[ptr_delay_32] = let_68;
      let_71_delayed_32_buf[ptr_delay_32] = let_71;
      let_74_delayed_32_buf[ptr_delay_32] = let_74;
      let_77_delayed_32_buf[ptr_delay_32] = let_77;
      let_80_delayed_32_buf[ptr_delay_32] = let_80;
      let_83_delayed_32_buf[ptr_delay_32] = let_83;
      let_86_delayed_32_buf[ptr_delay_32] = let_86;
      let_89_delayed_32_buf[ptr_delay_32] = let_89;
      let_92_delayed_32_buf[ptr_delay_32] = let_92;
      let_95_delayed_32_buf[ptr_delay_32] = let_95;
      let_98_delayed_32_buf[ptr_delay_32] = let_98;
      let_101_delayed_32_buf[ptr_delay_32] = let_101;
      let_104_delayed_32_buf[ptr_delay_32] = let_104;
      let_107_delayed_32_buf[ptr_delay_32] = let_107;
      let_110_delayed_32_buf[ptr_delay_32] = let_110;
      let_113_delayed_32_buf[ptr_delay_32] = let_113;
      let_116_delayed_32_buf[ptr_delay_32] = let_116;
      let_119_delayed_32_buf[ptr_delay_32] = let_119;
      let_122_delayed_32_buf[ptr_delay_32] = let_122;
      let_125_delayed_32_buf[ptr_delay_32] = let_125;
      let_128_delayed_32_buf[ptr_delay_32] = let_128;
      let_131_delayed_32_buf[ptr_delay_32] = let_131;
      let_134_delayed_32_buf[ptr_delay_32] = let_134;
      let_137_delayed_32_buf[ptr_delay_32] = let_137;
      let_140_delayed_32_buf[ptr_delay_32] = let_140;
      let_143_delayed_32_buf[ptr_delay_32] = let_143;
      let_146_delayed_32_buf[ptr_delay_32] = let_146;
      let_149_delayed_32_buf[ptr_delay_32] = let_149;
      let_152_delayed_32_buf[ptr_delay_32] = let_152;
      let_155_delayed_32_buf[ptr_delay_32] = let_155;
      let_158_delayed_32_buf[ptr_delay_32] = let_158;
      let_163_delayed_1_buf[ptr_delay_1] = let_163;
      let_168_delayed_1_buf[ptr_delay_1] = let_168;
      ptr_delay_32 < 31 ? (++ptr_delay_32) : (ptr_delay_32 = 0);
      ptr_delay_1 < 0 ? (++ptr_delay_1) : (ptr_delay_1 = 0);
    } // if not empty
  } // for module_1
} // Module1Func

void Module2Func(
  /*output*/ hls::stream<Data<ap_uint<512>>>& dram_blur_y_bank_1_fifo, 
  /* input*/ hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = dram_blur_y_bank_1_fifo
#pragma HLS aggregate bit variable = fifo_ld_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_2:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty())
    {
      haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t fifo_ref_0;
      ap_uint<512> dram_blur_y_bank_1_buf;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      dram_blur_y_bank_1_buf(511, 496) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_0);
      dram_blur_y_bank_1_buf(495, 480) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_1);
      dram_blur_y_bank_1_buf(479, 464) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_2);
      dram_blur_y_bank_1_buf(463, 448) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_3);
      dram_blur_y_bank_1_buf(447, 432) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_4);
      dram_blur_y_bank_1_buf(431, 416) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_5);
      dram_blur_y_bank_1_buf(415, 400) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_6);
      dram_blur_y_bank_1_buf(399, 384) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_7);
      dram_blur_y_bank_1_buf(383, 368) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_8);
      dram_blur_y_bank_1_buf(367, 352) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_9);
      dram_blur_y_bank_1_buf(351, 336) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_10);
      dram_blur_y_bank_1_buf(335, 320) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_11);
      dram_blur_y_bank_1_buf(319, 304) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_12);
      dram_blur_y_bank_1_buf(303, 288) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_13);
      dram_blur_y_bank_1_buf(287, 272) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_14);
      dram_blur_y_bank_1_buf(271, 256) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_15);
      dram_blur_y_bank_1_buf(255, 240) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_16);
      dram_blur_y_bank_1_buf(239, 224) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_17);
      dram_blur_y_bank_1_buf(223, 208) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_18);
      dram_blur_y_bank_1_buf(207, 192) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_19);
      dram_blur_y_bank_1_buf(191, 176) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_20);
      dram_blur_y_bank_1_buf(175, 160) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_21);
      dram_blur_y_bank_1_buf(159, 144) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_22);
      dram_blur_y_bank_1_buf(143, 128) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_23);
      dram_blur_y_bank_1_buf(127, 112) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_24);
      dram_blur_y_bank_1_buf(111, 96) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_25);
      dram_blur_y_bank_1_buf(95, 80) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_26);
      dram_blur_y_bank_1_buf(79, 64) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_27);
      dram_blur_y_bank_1_buf(63, 48) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_28);
      dram_blur_y_bank_1_buf(47, 32) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_29);
      dram_blur_y_bank_1_buf(31, 16) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_30);
      dram_blur_y_bank_1_buf(15, 0) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_31);
      WriteData(dram_blur_y_bank_1_fifo, dram_blur_y_bank_1_buf, enabled);
    } // if not empty
  } // for module_2
} // Module2Func

extern "C" {

void blur_kernel(
  ap_uint<512>* bank_1_blur_y, 
  ap_uint<512>* bank_0_input, 
  uint64_t coalesced_data_num)
{
#pragma HLS interface m_axi port = bank_1_blur_y offset = slave bundle = blur_y_bank_1 depth = 32834
#pragma HLS interface m_axi port = bank_0_input offset = slave bundle = input_bank_0 depth = 32834
#pragma HLS interface s_axilite port = bank_1_blur_y bundle = control
#pragma HLS interface s_axilite port = bank_0_input bundle = control
#pragma HLS interface s_axilite port = coalesced_data_num bundle = control
#pragma HLS interface s_axilite port = return bundle = control

  hls::stream<Data<ap_uint<512>>> bank_0_input_buf("bank_0_input_buf");
#pragma HLS stream variable = bank_0_input_buf depth = 32
#pragma HLS aggregate bit variable = bank_0_input_buf
  hls::stream<Data<ap_uint<512>>> bank_1_blur_y_buf("bank_1_blur_y_buf");
#pragma HLS stream variable = bank_1_blur_y_buf depth = 32
#pragma HLS aggregate bit variable = bank_1_blur_y_buf

  hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>> from_input_bank_0_to_module_0("from_input_bank_0_to_module_0");
#pragma HLS stream variable = from_input_bank_0_to_module_0 depth = 3
#pragma HLS aggregate bit variable = from_input_bank_0_to_module_0
  hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>> from_module_0_to_blur_y_bank_1("from_module_0_to_blur_y_bank_1");
#pragma HLS stream variable = from_module_0_to_blur_y_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_module_0_to_blur_y_bank_1

#pragma HLS dataflow
  BurstRead(bank_0_input_buf, bank_0_input, coalesced_data_num);
  Module0Func(
      /*output*/ from_input_bank_0_to_module_0, 
      /* input*/ bank_0_input_buf);
  Module1Func(
      /*output*/ from_module_0_to_blur_y_bank_1, 
      /* input*/ from_input_bank_0_to_module_0);
  Module2Func(
      /*output*/ bank_1_blur_y_buf, 
      /* input*/ from_module_0_to_blur_y_bank_1);
  BurstWrite(bank_1_blur_y, bank_1_blur_y_buf, coalesced_data_num);
}

}  // extern "C"
