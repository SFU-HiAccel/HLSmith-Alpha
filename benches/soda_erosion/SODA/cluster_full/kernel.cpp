// this file can be generated from the following SODA DSL
/*
kernel: erosion
burst width: 512
iterate: 1
unroll factor: 32
input dram 0 int16: input(480, *)
local int16: tmp(0, 9) = min(cr_var_1(0, 0), cr_var_1(0, 1), cr_var_1(0, 2), input(0, 9))
local int16: cr_var_0(0, 0) = min(input(0, 0), input(0, 10))
local int16: cr_var_1(0, 0) = min(cr_var_0(0, 0), cr_var_0(0, 6), cr_var_0(0, 3))
local int16: cr_var_2(0, 0) = min(tmp(0, 0), tmp(10, 0))
local int16: cr_var_3(0, 0) = min(cr_var_2(0, 0), cr_var_2(6, 0), cr_var_2(3, 0))
output dram 1 int16: output(9, 0) = min(cr_var_3(0, 0), cr_var_3(1, 0), cr_var_3(2, 0), tmp(9, 0))
border: ignore
cluster: full
*/

// stencil window size: (19, 19)
// stencil distace: 18450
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

struct __attribute__((packed)) haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t {
  int16_t val_0;
  int16_t val_1;
  int16_t val_2;
  int16_t val_3;
  int16_t val_4;
  int16_t val_5;
  int16_t val_6;
  int16_t val_7;
  int16_t val_8;
  int16_t val_9;
  int16_t val_10;
  int16_t val_11;
  int16_t val_12;
  int16_t val_13;
  int16_t val_14;
  int16_t val_15;
  int16_t val_16;
  int16_t val_17;
  int16_t val_18;
  int16_t val_19;
  int16_t val_20;
  int16_t val_21;
  int16_t val_22;
  int16_t val_23;
  int16_t val_24;
  int16_t val_25;
  int16_t val_26;
  int16_t val_27;
  int16_t val_28;
  int16_t val_29;
  int16_t val_30;
  int16_t val_31;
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
  /*output*/ hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>>& fifo_st_0, 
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
      WriteData(fifo_st_0, {Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(511, 496))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(495, 480))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(479, 464))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(463, 448))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(447, 432))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(431, 416))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(415, 400))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(399, 384))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(383, 368))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(367, 352))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(351, 336))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(335, 320))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(319, 304))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(303, 288))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(287, 272))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(271, 256))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(255, 240))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(239, 224))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(223, 208))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(207, 192))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(191, 176))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(175, 160))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(159, 144))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(143, 128))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(127, 112))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(111, 96))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(95, 80))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(79, 64))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(63, 48))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(47, 32))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(31, 16))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_input_bank_0_buf(15, 0)))}, enabled);
    } // if not empty
  } // for module_0
} // Module0Func

void Module1Func(
  /*output*/ hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<9> ptr_delay_288 = 0;
  ap_uint<5> ptr_delay_32 = 0;
  ap_uint<7> ptr_delay_96 = 0;
  ap_uint<1> ptr_delay_1 = 0;
  int16_t let_0_delayed_288_buf[288];
  int16_t let_2_delayed_288_buf[288];
  int16_t let_4_delayed_288_buf[288];
  int16_t let_6_delayed_288_buf[288];
  int16_t let_8_delayed_288_buf[288];
  int16_t let_10_delayed_288_buf[288];
  int16_t let_12_delayed_288_buf[288];
  int16_t let_14_delayed_288_buf[288];
  int16_t let_16_delayed_288_buf[288];
  int16_t let_18_delayed_288_buf[288];
  int16_t let_20_delayed_288_buf[288];
  int16_t let_22_delayed_288_buf[288];
  int16_t let_24_delayed_288_buf[288];
  int16_t let_26_delayed_288_buf[288];
  int16_t let_28_delayed_288_buf[288];
  int16_t let_30_delayed_288_buf[288];
  int16_t let_32_delayed_288_buf[288];
  int16_t let_34_delayed_288_buf[288];
  int16_t let_36_delayed_288_buf[288];
  int16_t let_38_delayed_288_buf[288];
  int16_t let_40_delayed_288_buf[288];
  int16_t let_42_delayed_288_buf[288];
  int16_t let_44_delayed_288_buf[288];
  int16_t let_46_delayed_288_buf[288];
  int16_t let_48_delayed_288_buf[288];
  int16_t let_50_delayed_288_buf[288];
  int16_t let_52_delayed_288_buf[288];
  int16_t let_54_delayed_288_buf[288];
  int16_t let_56_delayed_288_buf[288];
  int16_t let_58_delayed_288_buf[288];
  int16_t let_60_delayed_288_buf[288];
  int16_t let_62_delayed_288_buf[288];
  int16_t let_65_delayed_32_buf[32];
  int16_t let_68_delayed_32_buf[32];
  int16_t let_71_delayed_32_buf[32];
  int16_t let_74_delayed_32_buf[32];
  int16_t let_77_delayed_32_buf[32];
  int16_t let_80_delayed_32_buf[32];
  int16_t let_83_delayed_32_buf[32];
  int16_t let_86_delayed_32_buf[32];
  int16_t let_89_delayed_32_buf[32];
  int16_t let_92_delayed_32_buf[32];
  int16_t let_95_delayed_32_buf[32];
  int16_t let_98_delayed_32_buf[32];
  int16_t let_101_delayed_32_buf[32];
  int16_t let_104_delayed_32_buf[32];
  int16_t let_107_delayed_32_buf[32];
  int16_t let_110_delayed_32_buf[32];
  int16_t let_113_delayed_32_buf[32];
  int16_t let_116_delayed_32_buf[32];
  int16_t let_119_delayed_32_buf[32];
  int16_t let_122_delayed_32_buf[32];
  int16_t let_125_delayed_32_buf[32];
  int16_t let_128_delayed_32_buf[32];
  int16_t let_131_delayed_32_buf[32];
  int16_t let_134_delayed_32_buf[32];
  int16_t let_137_delayed_32_buf[32];
  int16_t let_140_delayed_32_buf[32];
  int16_t let_143_delayed_32_buf[32];
  int16_t let_146_delayed_32_buf[32];
  int16_t let_149_delayed_32_buf[32];
  int16_t let_152_delayed_32_buf[32];
  int16_t let_155_delayed_32_buf[32];
  int16_t let_158_delayed_32_buf[32];
  int16_t let_163_delayed_96_buf[96];
  int16_t let_168_delayed_96_buf[96];
  int16_t let_173_delayed_96_buf[96];
  int16_t let_178_delayed_96_buf[96];
  int16_t let_183_delayed_96_buf[96];
  int16_t let_188_delayed_96_buf[96];
  int16_t let_193_delayed_96_buf[96];
  int16_t let_198_delayed_96_buf[96];
  int16_t let_203_delayed_96_buf[96];
  int16_t let_208_delayed_96_buf[96];
  int16_t let_213_delayed_96_buf[96];
  int16_t let_218_delayed_96_buf[96];
  int16_t let_223_delayed_96_buf[96];
  int16_t let_228_delayed_96_buf[96];
  int16_t let_233_delayed_96_buf[96];
  int16_t let_238_delayed_96_buf[96];
  int16_t let_243_delayed_96_buf[96];
  int16_t let_248_delayed_96_buf[96];
  int16_t let_253_delayed_96_buf[96];
  int16_t let_258_delayed_96_buf[96];
  int16_t let_263_delayed_96_buf[96];
  int16_t let_268_delayed_96_buf[96];
  int16_t let_273_delayed_96_buf[96];
  int16_t let_278_delayed_96_buf[96];
  int16_t let_283_delayed_96_buf[96];
  int16_t let_288_delayed_96_buf[96];
  int16_t let_293_delayed_96_buf[96];
  int16_t let_298_delayed_96_buf[96];
  int16_t let_303_delayed_96_buf[96];
  int16_t let_308_delayed_96_buf[96];
  int16_t let_313_delayed_96_buf[96];
  int16_t let_318_delayed_96_buf[96];
  int16_t let_321_delayed_96_buf[96];
  int16_t let_324_delayed_96_buf[96];
  int16_t let_327_delayed_96_buf[96];
  int16_t let_330_delayed_96_buf[96];
  int16_t let_333_delayed_96_buf[96];
  int16_t let_336_delayed_96_buf[96];
  int16_t let_339_delayed_96_buf[96];
  int16_t let_342_delayed_96_buf[96];
  int16_t let_345_delayed_96_buf[96];
  int16_t let_348_delayed_96_buf[96];
  int16_t let_351_delayed_96_buf[96];
  int16_t let_354_delayed_96_buf[96];
  int16_t let_357_delayed_96_buf[96];
  int16_t let_360_delayed_96_buf[96];
  int16_t let_363_delayed_96_buf[96];
  int16_t let_366_delayed_96_buf[96];
  int16_t let_369_delayed_96_buf[96];
  int16_t let_372_delayed_96_buf[96];
  int16_t let_375_delayed_96_buf[96];
  int16_t let_378_delayed_96_buf[96];
  int16_t let_381_delayed_96_buf[96];
  int16_t let_384_delayed_96_buf[96];
  int16_t let_387_delayed_96_buf[96];
  int16_t let_390_delayed_96_buf[96];
  int16_t let_393_delayed_96_buf[96];
  int16_t let_396_delayed_96_buf[96];
  int16_t let_399_delayed_96_buf[96];
  int16_t let_402_delayed_96_buf[96];
  int16_t let_405_delayed_96_buf[96];
  int16_t let_408_delayed_96_buf[96];
  int16_t let_411_delayed_96_buf[96];
  int16_t let_414_delayed_96_buf[96];
  int16_t let_419_delayed_32_buf[32];
  int16_t let_424_delayed_32_buf[32];
  int16_t let_429_delayed_32_buf[32];
  int16_t let_434_delayed_32_buf[32];
  int16_t let_439_delayed_32_buf[32];
  int16_t let_444_delayed_32_buf[32];
  int16_t let_449_delayed_32_buf[32];
  int16_t let_454_delayed_32_buf[32];
  int16_t let_459_delayed_32_buf[32];
  int16_t let_464_delayed_32_buf[32];
  int16_t let_469_delayed_32_buf[32];
  int16_t let_474_delayed_32_buf[32];
  int16_t let_479_delayed_32_buf[32];
  int16_t let_484_delayed_32_buf[32];
  int16_t let_489_delayed_32_buf[32];
  int16_t let_494_delayed_32_buf[32];
  int16_t let_499_delayed_32_buf[32];
  int16_t let_504_delayed_32_buf[32];
  int16_t let_509_delayed_32_buf[32];
  int16_t let_514_delayed_32_buf[32];
  int16_t let_519_delayed_32_buf[32];
  int16_t let_524_delayed_32_buf[32];
  int16_t let_529_delayed_32_buf[32];
  int16_t let_534_delayed_32_buf[32];
  int16_t let_539_delayed_32_buf[32];
  int16_t let_544_delayed_32_buf[32];
  int16_t let_549_delayed_32_buf[32];
  int16_t let_554_delayed_32_buf[32];
  int16_t let_559_delayed_32_buf[32];
  int16_t let_564_delayed_32_buf[32];
  int16_t let_569_delayed_32_buf[32];
  int16_t let_574_delayed_32_buf[32];
  int16_t let_577_delayed_32_buf[32];
  int16_t let_675_delayed_1_buf[1];
  int16_t let_580_delayed_32_buf[32];
  int16_t let_683_delayed_1_buf[1];
  int16_t let_583_delayed_32_buf[32];
  int16_t let_691_delayed_1_buf[1];
  int16_t let_586_delayed_32_buf[32];
  int16_t let_699_delayed_1_buf[1];
  int16_t let_589_delayed_32_buf[32];
  int16_t let_707_delayed_1_buf[1];
  int16_t let_592_delayed_32_buf[32];
  int16_t let_715_delayed_1_buf[1];
  int16_t let_595_delayed_32_buf[32];
  int16_t let_723_delayed_1_buf[1];
  int16_t let_598_delayed_32_buf[32];
  int16_t let_731_delayed_1_buf[1];
  int16_t let_601_delayed_32_buf[32];
  int16_t let_739_delayed_1_buf[1];
  int16_t let_604_delayed_32_buf[32];
  int16_t let_747_delayed_1_buf[1];
  int16_t let_607_delayed_32_buf[32];
  int16_t let_759_delayed_1_buf[1];
  int16_t let_610_delayed_32_buf[32];
  int16_t let_771_delayed_1_buf[1];
  int16_t let_613_delayed_32_buf[32];
  int16_t let_783_delayed_1_buf[1];
  int16_t let_616_delayed_32_buf[32];
  int16_t let_795_delayed_1_buf[1];
  int16_t let_619_delayed_32_buf[32];
  int16_t let_807_delayed_1_buf[1];
  int16_t let_622_delayed_32_buf[32];
  int16_t let_819_delayed_1_buf[1];
  int16_t let_625_delayed_32_buf[32];
  int16_t let_628_delayed_32_buf[32];
  int16_t let_631_delayed_32_buf[32];
  int16_t let_634_delayed_32_buf[32];
  int16_t let_637_delayed_32_buf[32];
  int16_t let_640_delayed_32_buf[32];
  int16_t let_643_delayed_32_buf[32];
  int16_t let_646_delayed_32_buf[32];
  int16_t let_649_delayed_32_buf[32];
  int16_t let_652_delayed_32_buf[32];
  int16_t let_655_delayed_32_buf[32];
  int16_t let_658_delayed_32_buf[32];
  int16_t let_661_delayed_32_buf[32];
  int16_t let_664_delayed_32_buf[32];
  int16_t let_667_delayed_32_buf[32];
  int16_t let_670_delayed_32_buf[32];
  int16_t let_1056_delayed_1_buf[1];
  int16_t let_1058_delayed_1_buf[1];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = let_0_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_2_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_4_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_6_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_8_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_10_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_12_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_14_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_16_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_18_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_20_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_22_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_24_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_26_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_28_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_30_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_32_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_34_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_36_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_38_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_40_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_42_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_44_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_46_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_48_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_50_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_52_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_54_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_56_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_58_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_60_delayed_288_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_62_delayed_288_buf type = ram_s2p latency = 3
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
#pragma HLS bind_storage variable = let_163_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_168_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_173_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_178_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_183_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_188_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_193_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_198_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_203_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_208_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_213_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_218_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_223_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_228_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_233_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_238_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_243_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_248_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_253_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_258_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_263_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_268_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_273_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_278_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_283_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_288_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_293_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_298_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_303_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_308_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_313_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_318_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_321_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_324_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_327_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_330_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_333_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_336_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_339_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_342_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_345_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_348_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_351_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_354_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_357_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_360_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_363_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_366_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_369_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_372_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_375_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_378_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_381_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_384_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_387_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_390_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_393_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_396_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_399_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_402_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_405_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_408_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_411_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_414_delayed_96_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_419_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_424_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_429_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_434_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_439_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_444_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_449_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_454_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_459_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_464_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_469_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_474_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_479_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_484_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_489_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_494_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_499_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_504_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_509_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_514_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_519_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_524_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_529_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_534_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_539_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_544_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_549_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_554_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_559_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_564_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_569_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_574_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_577_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_675_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_580_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_683_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_583_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_691_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_586_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_699_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_589_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_707_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_592_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_715_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_595_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_723_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_598_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_731_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_601_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_739_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_604_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_747_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_607_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_759_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_610_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_771_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_613_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_783_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_616_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_795_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_619_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_807_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_622_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_819_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_625_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_628_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_631_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_634_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_637_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_640_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_643_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_646_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_649_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_652_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_655_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_658_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_661_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_664_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_667_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_670_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_1056_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_1058_delayed_1_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_1:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = let_0_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_2_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_4_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_6_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_8_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_10_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_12_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_14_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_16_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_18_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_20_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_22_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_24_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_26_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_28_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_30_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_32_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_34_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_36_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_38_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_40_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_42_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_44_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_46_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_48_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_50_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_52_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_54_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_56_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_58_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_60_delayed_288_buf distance = 288
#pragma HLS dependence inter true variable = let_62_delayed_288_buf distance = 288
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
#pragma HLS dependence inter true variable = let_163_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_168_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_173_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_178_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_183_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_188_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_193_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_198_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_203_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_208_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_213_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_218_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_223_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_228_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_233_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_238_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_243_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_248_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_253_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_258_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_263_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_268_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_273_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_278_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_283_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_288_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_293_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_298_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_303_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_308_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_313_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_318_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_321_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_324_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_327_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_330_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_333_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_336_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_339_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_342_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_345_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_348_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_351_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_354_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_357_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_360_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_363_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_366_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_369_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_372_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_375_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_378_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_381_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_384_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_387_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_390_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_393_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_396_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_399_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_402_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_405_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_408_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_411_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_414_delayed_96_buf distance = 96
#pragma HLS dependence inter true variable = let_419_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_424_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_429_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_434_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_439_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_444_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_449_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_454_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_459_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_464_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_469_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_474_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_479_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_484_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_489_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_494_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_499_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_504_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_509_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_514_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_519_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_524_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_529_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_534_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_539_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_544_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_549_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_554_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_559_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_564_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_569_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_574_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_577_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_675_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_580_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_683_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_583_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_691_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_586_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_699_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_589_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_707_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_592_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_715_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_595_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_723_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_598_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_731_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_601_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_739_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_604_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_747_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_607_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_759_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_610_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_771_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_613_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_783_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_616_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_795_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_619_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_807_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_622_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_819_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_625_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_628_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_631_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_634_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_637_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_640_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_643_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_646_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_649_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_652_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_655_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_658_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_661_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_664_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_667_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_670_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_1056_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_1058_delayed_1_buf distance = 1
    if (!fifo_ld_0.empty())
    {
      haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t let_0_delayed_288 = let_0_delayed_288_buf[ptr_delay_288];;
      const int16_t let_2_delayed_288 = let_2_delayed_288_buf[ptr_delay_288];;
      const int16_t let_4_delayed_288 = let_4_delayed_288_buf[ptr_delay_288];;
      const int16_t let_6_delayed_288 = let_6_delayed_288_buf[ptr_delay_288];;
      const int16_t let_8_delayed_288 = let_8_delayed_288_buf[ptr_delay_288];;
      const int16_t let_10_delayed_288 = let_10_delayed_288_buf[ptr_delay_288];;
      const int16_t let_12_delayed_288 = let_12_delayed_288_buf[ptr_delay_288];;
      const int16_t let_14_delayed_288 = let_14_delayed_288_buf[ptr_delay_288];;
      const int16_t let_16_delayed_288 = let_16_delayed_288_buf[ptr_delay_288];;
      const int16_t let_18_delayed_288 = let_18_delayed_288_buf[ptr_delay_288];;
      const int16_t let_20_delayed_288 = let_20_delayed_288_buf[ptr_delay_288];;
      const int16_t let_22_delayed_288 = let_22_delayed_288_buf[ptr_delay_288];;
      const int16_t let_24_delayed_288 = let_24_delayed_288_buf[ptr_delay_288];;
      const int16_t let_26_delayed_288 = let_26_delayed_288_buf[ptr_delay_288];;
      const int16_t let_28_delayed_288 = let_28_delayed_288_buf[ptr_delay_288];;
      const int16_t let_30_delayed_288 = let_30_delayed_288_buf[ptr_delay_288];;
      const int16_t let_32_delayed_288 = let_32_delayed_288_buf[ptr_delay_288];;
      const int16_t let_34_delayed_288 = let_34_delayed_288_buf[ptr_delay_288];;
      const int16_t let_36_delayed_288 = let_36_delayed_288_buf[ptr_delay_288];;
      const int16_t let_38_delayed_288 = let_38_delayed_288_buf[ptr_delay_288];;
      const int16_t let_40_delayed_288 = let_40_delayed_288_buf[ptr_delay_288];;
      const int16_t let_42_delayed_288 = let_42_delayed_288_buf[ptr_delay_288];;
      const int16_t let_44_delayed_288 = let_44_delayed_288_buf[ptr_delay_288];;
      const int16_t let_46_delayed_288 = let_46_delayed_288_buf[ptr_delay_288];;
      const int16_t let_48_delayed_288 = let_48_delayed_288_buf[ptr_delay_288];;
      const int16_t let_50_delayed_288 = let_50_delayed_288_buf[ptr_delay_288];;
      const int16_t let_52_delayed_288 = let_52_delayed_288_buf[ptr_delay_288];;
      const int16_t let_54_delayed_288 = let_54_delayed_288_buf[ptr_delay_288];;
      const int16_t let_56_delayed_288 = let_56_delayed_288_buf[ptr_delay_288];;
      const int16_t let_58_delayed_288 = let_58_delayed_288_buf[ptr_delay_288];;
      const int16_t let_60_delayed_288 = let_60_delayed_288_buf[ptr_delay_288];;
      const int16_t let_62_delayed_288 = let_62_delayed_288_buf[ptr_delay_288];;
      const int16_t let_65_delayed_32 = let_65_delayed_32_buf[ptr_delay_32];;
      const int16_t let_68_delayed_32 = let_68_delayed_32_buf[ptr_delay_32];;
      const int16_t let_71_delayed_32 = let_71_delayed_32_buf[ptr_delay_32];;
      const int16_t let_74_delayed_32 = let_74_delayed_32_buf[ptr_delay_32];;
      const int16_t let_77_delayed_32 = let_77_delayed_32_buf[ptr_delay_32];;
      const int16_t let_80_delayed_32 = let_80_delayed_32_buf[ptr_delay_32];;
      const int16_t let_83_delayed_32 = let_83_delayed_32_buf[ptr_delay_32];;
      const int16_t let_86_delayed_32 = let_86_delayed_32_buf[ptr_delay_32];;
      const int16_t let_89_delayed_32 = let_89_delayed_32_buf[ptr_delay_32];;
      const int16_t let_92_delayed_32 = let_92_delayed_32_buf[ptr_delay_32];;
      const int16_t let_95_delayed_32 = let_95_delayed_32_buf[ptr_delay_32];;
      const int16_t let_98_delayed_32 = let_98_delayed_32_buf[ptr_delay_32];;
      const int16_t let_101_delayed_32 = let_101_delayed_32_buf[ptr_delay_32];;
      const int16_t let_104_delayed_32 = let_104_delayed_32_buf[ptr_delay_32];;
      const int16_t let_107_delayed_32 = let_107_delayed_32_buf[ptr_delay_32];;
      const int16_t let_110_delayed_32 = let_110_delayed_32_buf[ptr_delay_32];;
      const int16_t let_113_delayed_32 = let_113_delayed_32_buf[ptr_delay_32];;
      const int16_t let_116_delayed_32 = let_116_delayed_32_buf[ptr_delay_32];;
      const int16_t let_119_delayed_32 = let_119_delayed_32_buf[ptr_delay_32];;
      const int16_t let_122_delayed_32 = let_122_delayed_32_buf[ptr_delay_32];;
      const int16_t let_125_delayed_32 = let_125_delayed_32_buf[ptr_delay_32];;
      const int16_t let_128_delayed_32 = let_128_delayed_32_buf[ptr_delay_32];;
      const int16_t let_131_delayed_32 = let_131_delayed_32_buf[ptr_delay_32];;
      const int16_t let_134_delayed_32 = let_134_delayed_32_buf[ptr_delay_32];;
      const int16_t let_137_delayed_32 = let_137_delayed_32_buf[ptr_delay_32];;
      const int16_t let_140_delayed_32 = let_140_delayed_32_buf[ptr_delay_32];;
      const int16_t let_143_delayed_32 = let_143_delayed_32_buf[ptr_delay_32];;
      const int16_t let_146_delayed_32 = let_146_delayed_32_buf[ptr_delay_32];;
      const int16_t let_149_delayed_32 = let_149_delayed_32_buf[ptr_delay_32];;
      const int16_t let_152_delayed_32 = let_152_delayed_32_buf[ptr_delay_32];;
      const int16_t let_155_delayed_32 = let_155_delayed_32_buf[ptr_delay_32];;
      const int16_t let_158_delayed_32 = let_158_delayed_32_buf[ptr_delay_32];;
      const int16_t let_163_delayed_96 = let_163_delayed_96_buf[ptr_delay_96];;
      const int16_t let_168_delayed_96 = let_168_delayed_96_buf[ptr_delay_96];;
      const int16_t let_173_delayed_96 = let_173_delayed_96_buf[ptr_delay_96];;
      const int16_t let_178_delayed_96 = let_178_delayed_96_buf[ptr_delay_96];;
      const int16_t let_183_delayed_96 = let_183_delayed_96_buf[ptr_delay_96];;
      const int16_t let_188_delayed_96 = let_188_delayed_96_buf[ptr_delay_96];;
      const int16_t let_193_delayed_96 = let_193_delayed_96_buf[ptr_delay_96];;
      const int16_t let_198_delayed_96 = let_198_delayed_96_buf[ptr_delay_96];;
      const int16_t let_203_delayed_96 = let_203_delayed_96_buf[ptr_delay_96];;
      const int16_t let_208_delayed_96 = let_208_delayed_96_buf[ptr_delay_96];;
      const int16_t let_213_delayed_96 = let_213_delayed_96_buf[ptr_delay_96];;
      const int16_t let_218_delayed_96 = let_218_delayed_96_buf[ptr_delay_96];;
      const int16_t let_223_delayed_96 = let_223_delayed_96_buf[ptr_delay_96];;
      const int16_t let_228_delayed_96 = let_228_delayed_96_buf[ptr_delay_96];;
      const int16_t let_233_delayed_96 = let_233_delayed_96_buf[ptr_delay_96];;
      const int16_t let_238_delayed_96 = let_238_delayed_96_buf[ptr_delay_96];;
      const int16_t let_243_delayed_96 = let_243_delayed_96_buf[ptr_delay_96];;
      const int16_t let_248_delayed_96 = let_248_delayed_96_buf[ptr_delay_96];;
      const int16_t let_253_delayed_96 = let_253_delayed_96_buf[ptr_delay_96];;
      const int16_t let_258_delayed_96 = let_258_delayed_96_buf[ptr_delay_96];;
      const int16_t let_263_delayed_96 = let_263_delayed_96_buf[ptr_delay_96];;
      const int16_t let_268_delayed_96 = let_268_delayed_96_buf[ptr_delay_96];;
      const int16_t let_273_delayed_96 = let_273_delayed_96_buf[ptr_delay_96];;
      const int16_t let_278_delayed_96 = let_278_delayed_96_buf[ptr_delay_96];;
      const int16_t let_283_delayed_96 = let_283_delayed_96_buf[ptr_delay_96];;
      const int16_t let_288_delayed_96 = let_288_delayed_96_buf[ptr_delay_96];;
      const int16_t let_293_delayed_96 = let_293_delayed_96_buf[ptr_delay_96];;
      const int16_t let_298_delayed_96 = let_298_delayed_96_buf[ptr_delay_96];;
      const int16_t let_303_delayed_96 = let_303_delayed_96_buf[ptr_delay_96];;
      const int16_t let_308_delayed_96 = let_308_delayed_96_buf[ptr_delay_96];;
      const int16_t let_313_delayed_96 = let_313_delayed_96_buf[ptr_delay_96];;
      const int16_t let_318_delayed_96 = let_318_delayed_96_buf[ptr_delay_96];;
      const int16_t let_321_delayed_96 = let_321_delayed_96_buf[ptr_delay_96];;
      const int16_t let_324_delayed_96 = let_324_delayed_96_buf[ptr_delay_96];;
      const int16_t let_327_delayed_96 = let_327_delayed_96_buf[ptr_delay_96];;
      const int16_t let_330_delayed_96 = let_330_delayed_96_buf[ptr_delay_96];;
      const int16_t let_333_delayed_96 = let_333_delayed_96_buf[ptr_delay_96];;
      const int16_t let_336_delayed_96 = let_336_delayed_96_buf[ptr_delay_96];;
      const int16_t let_339_delayed_96 = let_339_delayed_96_buf[ptr_delay_96];;
      const int16_t let_342_delayed_96 = let_342_delayed_96_buf[ptr_delay_96];;
      const int16_t let_345_delayed_96 = let_345_delayed_96_buf[ptr_delay_96];;
      const int16_t let_348_delayed_96 = let_348_delayed_96_buf[ptr_delay_96];;
      const int16_t let_351_delayed_96 = let_351_delayed_96_buf[ptr_delay_96];;
      const int16_t let_354_delayed_96 = let_354_delayed_96_buf[ptr_delay_96];;
      const int16_t let_357_delayed_96 = let_357_delayed_96_buf[ptr_delay_96];;
      const int16_t let_360_delayed_96 = let_360_delayed_96_buf[ptr_delay_96];;
      const int16_t let_363_delayed_96 = let_363_delayed_96_buf[ptr_delay_96];;
      const int16_t let_366_delayed_96 = let_366_delayed_96_buf[ptr_delay_96];;
      const int16_t let_369_delayed_96 = let_369_delayed_96_buf[ptr_delay_96];;
      const int16_t let_372_delayed_96 = let_372_delayed_96_buf[ptr_delay_96];;
      const int16_t let_375_delayed_96 = let_375_delayed_96_buf[ptr_delay_96];;
      const int16_t let_378_delayed_96 = let_378_delayed_96_buf[ptr_delay_96];;
      const int16_t let_381_delayed_96 = let_381_delayed_96_buf[ptr_delay_96];;
      const int16_t let_384_delayed_96 = let_384_delayed_96_buf[ptr_delay_96];;
      const int16_t let_387_delayed_96 = let_387_delayed_96_buf[ptr_delay_96];;
      const int16_t let_390_delayed_96 = let_390_delayed_96_buf[ptr_delay_96];;
      const int16_t let_393_delayed_96 = let_393_delayed_96_buf[ptr_delay_96];;
      const int16_t let_396_delayed_96 = let_396_delayed_96_buf[ptr_delay_96];;
      const int16_t let_399_delayed_96 = let_399_delayed_96_buf[ptr_delay_96];;
      const int16_t let_402_delayed_96 = let_402_delayed_96_buf[ptr_delay_96];;
      const int16_t let_405_delayed_96 = let_405_delayed_96_buf[ptr_delay_96];;
      const int16_t let_408_delayed_96 = let_408_delayed_96_buf[ptr_delay_96];;
      const int16_t let_411_delayed_96 = let_411_delayed_96_buf[ptr_delay_96];;
      const int16_t let_414_delayed_96 = let_414_delayed_96_buf[ptr_delay_96];;
      const int16_t let_419_delayed_32 = let_419_delayed_32_buf[ptr_delay_32];;
      const int16_t let_424_delayed_32 = let_424_delayed_32_buf[ptr_delay_32];;
      const int16_t let_429_delayed_32 = let_429_delayed_32_buf[ptr_delay_32];;
      const int16_t let_434_delayed_32 = let_434_delayed_32_buf[ptr_delay_32];;
      const int16_t let_439_delayed_32 = let_439_delayed_32_buf[ptr_delay_32];;
      const int16_t let_444_delayed_32 = let_444_delayed_32_buf[ptr_delay_32];;
      const int16_t let_449_delayed_32 = let_449_delayed_32_buf[ptr_delay_32];;
      const int16_t let_454_delayed_32 = let_454_delayed_32_buf[ptr_delay_32];;
      const int16_t let_459_delayed_32 = let_459_delayed_32_buf[ptr_delay_32];;
      const int16_t let_464_delayed_32 = let_464_delayed_32_buf[ptr_delay_32];;
      const int16_t let_469_delayed_32 = let_469_delayed_32_buf[ptr_delay_32];;
      const int16_t let_474_delayed_32 = let_474_delayed_32_buf[ptr_delay_32];;
      const int16_t let_479_delayed_32 = let_479_delayed_32_buf[ptr_delay_32];;
      const int16_t let_484_delayed_32 = let_484_delayed_32_buf[ptr_delay_32];;
      const int16_t let_489_delayed_32 = let_489_delayed_32_buf[ptr_delay_32];;
      const int16_t let_494_delayed_32 = let_494_delayed_32_buf[ptr_delay_32];;
      const int16_t let_499_delayed_32 = let_499_delayed_32_buf[ptr_delay_32];;
      const int16_t let_504_delayed_32 = let_504_delayed_32_buf[ptr_delay_32];;
      const int16_t let_509_delayed_32 = let_509_delayed_32_buf[ptr_delay_32];;
      const int16_t let_514_delayed_32 = let_514_delayed_32_buf[ptr_delay_32];;
      const int16_t let_519_delayed_32 = let_519_delayed_32_buf[ptr_delay_32];;
      const int16_t let_524_delayed_32 = let_524_delayed_32_buf[ptr_delay_32];;
      const int16_t let_529_delayed_32 = let_529_delayed_32_buf[ptr_delay_32];;
      const int16_t let_534_delayed_32 = let_534_delayed_32_buf[ptr_delay_32];;
      const int16_t let_539_delayed_32 = let_539_delayed_32_buf[ptr_delay_32];;
      const int16_t let_544_delayed_32 = let_544_delayed_32_buf[ptr_delay_32];;
      const int16_t let_549_delayed_32 = let_549_delayed_32_buf[ptr_delay_32];;
      const int16_t let_554_delayed_32 = let_554_delayed_32_buf[ptr_delay_32];;
      const int16_t let_559_delayed_32 = let_559_delayed_32_buf[ptr_delay_32];;
      const int16_t let_564_delayed_32 = let_564_delayed_32_buf[ptr_delay_32];;
      const int16_t let_569_delayed_32 = let_569_delayed_32_buf[ptr_delay_32];;
      const int16_t let_574_delayed_32 = let_574_delayed_32_buf[ptr_delay_32];;
      const int16_t let_577_delayed_32 = let_577_delayed_32_buf[ptr_delay_32];;
      const int16_t let_675_delayed_1 = let_675_delayed_1_buf[ptr_delay_1];;
      const int16_t let_580_delayed_32 = let_580_delayed_32_buf[ptr_delay_32];;
      const int16_t let_683_delayed_1 = let_683_delayed_1_buf[ptr_delay_1];;
      const int16_t let_583_delayed_32 = let_583_delayed_32_buf[ptr_delay_32];;
      const int16_t let_691_delayed_1 = let_691_delayed_1_buf[ptr_delay_1];;
      const int16_t let_586_delayed_32 = let_586_delayed_32_buf[ptr_delay_32];;
      const int16_t let_699_delayed_1 = let_699_delayed_1_buf[ptr_delay_1];;
      const int16_t let_589_delayed_32 = let_589_delayed_32_buf[ptr_delay_32];;
      const int16_t let_707_delayed_1 = let_707_delayed_1_buf[ptr_delay_1];;
      const int16_t let_592_delayed_32 = let_592_delayed_32_buf[ptr_delay_32];;
      const int16_t let_715_delayed_1 = let_715_delayed_1_buf[ptr_delay_1];;
      const int16_t let_595_delayed_32 = let_595_delayed_32_buf[ptr_delay_32];;
      const int16_t let_723_delayed_1 = let_723_delayed_1_buf[ptr_delay_1];;
      const int16_t let_598_delayed_32 = let_598_delayed_32_buf[ptr_delay_32];;
      const int16_t let_731_delayed_1 = let_731_delayed_1_buf[ptr_delay_1];;
      const int16_t let_601_delayed_32 = let_601_delayed_32_buf[ptr_delay_32];;
      const int16_t let_739_delayed_1 = let_739_delayed_1_buf[ptr_delay_1];;
      const int16_t let_604_delayed_32 = let_604_delayed_32_buf[ptr_delay_32];;
      const int16_t let_747_delayed_1 = let_747_delayed_1_buf[ptr_delay_1];;
      const int16_t let_607_delayed_32 = let_607_delayed_32_buf[ptr_delay_32];;
      const int16_t let_759_delayed_1 = let_759_delayed_1_buf[ptr_delay_1];;
      const int16_t let_610_delayed_32 = let_610_delayed_32_buf[ptr_delay_32];;
      const int16_t let_771_delayed_1 = let_771_delayed_1_buf[ptr_delay_1];;
      const int16_t let_613_delayed_32 = let_613_delayed_32_buf[ptr_delay_32];;
      const int16_t let_783_delayed_1 = let_783_delayed_1_buf[ptr_delay_1];;
      const int16_t let_616_delayed_32 = let_616_delayed_32_buf[ptr_delay_32];;
      const int16_t let_795_delayed_1 = let_795_delayed_1_buf[ptr_delay_1];;
      const int16_t let_619_delayed_32 = let_619_delayed_32_buf[ptr_delay_32];;
      const int16_t let_807_delayed_1 = let_807_delayed_1_buf[ptr_delay_1];;
      const int16_t let_622_delayed_32 = let_622_delayed_32_buf[ptr_delay_32];;
      const int16_t let_819_delayed_1 = let_819_delayed_1_buf[ptr_delay_1];;
      const int16_t let_625_delayed_32 = let_625_delayed_32_buf[ptr_delay_32];;
      const int16_t let_628_delayed_32 = let_628_delayed_32_buf[ptr_delay_32];;
      const int16_t let_631_delayed_32 = let_631_delayed_32_buf[ptr_delay_32];;
      const int16_t let_634_delayed_32 = let_634_delayed_32_buf[ptr_delay_32];;
      const int16_t let_637_delayed_32 = let_637_delayed_32_buf[ptr_delay_32];;
      const int16_t let_640_delayed_32 = let_640_delayed_32_buf[ptr_delay_32];;
      const int16_t let_643_delayed_32 = let_643_delayed_32_buf[ptr_delay_32];;
      const int16_t let_646_delayed_32 = let_646_delayed_32_buf[ptr_delay_32];;
      const int16_t let_649_delayed_32 = let_649_delayed_32_buf[ptr_delay_32];;
      const int16_t let_652_delayed_32 = let_652_delayed_32_buf[ptr_delay_32];;
      const int16_t let_655_delayed_32 = let_655_delayed_32_buf[ptr_delay_32];;
      const int16_t let_658_delayed_32 = let_658_delayed_32_buf[ptr_delay_32];;
      const int16_t let_661_delayed_32 = let_661_delayed_32_buf[ptr_delay_32];;
      const int16_t let_664_delayed_32 = let_664_delayed_32_buf[ptr_delay_32];;
      const int16_t let_667_delayed_32 = let_667_delayed_32_buf[ptr_delay_32];;
      const int16_t let_670_delayed_32 = let_670_delayed_32_buf[ptr_delay_32];;
      const int16_t let_1056_delayed_1 = let_1056_delayed_1_buf[ptr_delay_1];;
      const int16_t let_1058_delayed_1 = let_1058_delayed_1_buf[ptr_delay_1];;
      const int16_t let_0 = fifo_ref_0.val_0;
      const int16_t let_1 = fifo_ref_0.val_0;
      const int16_t let_2 = fifo_ref_0.val_1;
      const int16_t let_3 = fifo_ref_0.val_1;
      const int16_t let_4 = fifo_ref_0.val_2;
      const int16_t let_5 = fifo_ref_0.val_2;
      const int16_t let_6 = fifo_ref_0.val_3;
      const int16_t let_7 = fifo_ref_0.val_3;
      const int16_t let_8 = fifo_ref_0.val_4;
      const int16_t let_9 = fifo_ref_0.val_4;
      const int16_t let_10 = fifo_ref_0.val_5;
      const int16_t let_11 = fifo_ref_0.val_5;
      const int16_t let_12 = fifo_ref_0.val_6;
      const int16_t let_13 = fifo_ref_0.val_6;
      const int16_t let_14 = fifo_ref_0.val_7;
      const int16_t let_15 = fifo_ref_0.val_7;
      const int16_t let_16 = fifo_ref_0.val_8;
      const int16_t let_17 = fifo_ref_0.val_8;
      const int16_t let_18 = fifo_ref_0.val_9;
      const int16_t let_19 = fifo_ref_0.val_9;
      const int16_t let_20 = fifo_ref_0.val_10;
      const int16_t let_21 = fifo_ref_0.val_10;
      const int16_t let_22 = fifo_ref_0.val_11;
      const int16_t let_23 = fifo_ref_0.val_11;
      const int16_t let_24 = fifo_ref_0.val_12;
      const int16_t let_25 = fifo_ref_0.val_12;
      const int16_t let_26 = fifo_ref_0.val_13;
      const int16_t let_27 = fifo_ref_0.val_13;
      const int16_t let_28 = fifo_ref_0.val_14;
      const int16_t let_29 = fifo_ref_0.val_14;
      const int16_t let_30 = fifo_ref_0.val_15;
      const int16_t let_31 = fifo_ref_0.val_15;
      const int16_t let_32 = fifo_ref_0.val_16;
      const int16_t let_33 = fifo_ref_0.val_16;
      const int16_t let_34 = fifo_ref_0.val_17;
      const int16_t let_35 = fifo_ref_0.val_17;
      const int16_t let_36 = fifo_ref_0.val_18;
      const int16_t let_37 = fifo_ref_0.val_18;
      const int16_t let_38 = fifo_ref_0.val_19;
      const int16_t let_39 = fifo_ref_0.val_19;
      const int16_t let_40 = fifo_ref_0.val_20;
      const int16_t let_41 = fifo_ref_0.val_20;
      const int16_t let_42 = fifo_ref_0.val_21;
      const int16_t let_43 = fifo_ref_0.val_21;
      const int16_t let_44 = fifo_ref_0.val_22;
      const int16_t let_45 = fifo_ref_0.val_22;
      const int16_t let_46 = fifo_ref_0.val_23;
      const int16_t let_47 = fifo_ref_0.val_23;
      const int16_t let_48 = fifo_ref_0.val_24;
      const int16_t let_49 = fifo_ref_0.val_24;
      const int16_t let_50 = fifo_ref_0.val_25;
      const int16_t let_51 = fifo_ref_0.val_25;
      const int16_t let_52 = fifo_ref_0.val_26;
      const int16_t let_53 = fifo_ref_0.val_26;
      const int16_t let_54 = fifo_ref_0.val_27;
      const int16_t let_55 = fifo_ref_0.val_27;
      const int16_t let_56 = fifo_ref_0.val_28;
      const int16_t let_57 = fifo_ref_0.val_28;
      const int16_t let_58 = fifo_ref_0.val_29;
      const int16_t let_59 = fifo_ref_0.val_29;
      const int16_t let_60 = fifo_ref_0.val_30;
      const int16_t let_61 = fifo_ref_0.val_30;
      const int16_t let_62 = fifo_ref_0.val_31;
      const int16_t let_63 = fifo_ref_0.val_31;
      const int16_t let_64 = let_0_delayed_288;
      const int16_t let_65 = let_64;
      const int16_t let_66 = let_64;
      const int16_t let_67 = let_2_delayed_288;
      const int16_t let_68 = let_67;
      const int16_t let_69 = let_67;
      const int16_t let_70 = let_4_delayed_288;
      const int16_t let_71 = let_70;
      const int16_t let_72 = let_70;
      const int16_t let_73 = let_6_delayed_288;
      const int16_t let_74 = let_73;
      const int16_t let_75 = let_73;
      const int16_t let_76 = let_8_delayed_288;
      const int16_t let_77 = let_76;
      const int16_t let_78 = let_76;
      const int16_t let_79 = let_10_delayed_288;
      const int16_t let_80 = let_79;
      const int16_t let_81 = let_79;
      const int16_t let_82 = let_12_delayed_288;
      const int16_t let_83 = let_82;
      const int16_t let_84 = let_82;
      const int16_t let_85 = let_14_delayed_288;
      const int16_t let_86 = let_85;
      const int16_t let_87 = let_85;
      const int16_t let_88 = let_16_delayed_288;
      const int16_t let_89 = let_88;
      const int16_t let_90 = let_88;
      const int16_t let_91 = let_18_delayed_288;
      const int16_t let_92 = let_91;
      const int16_t let_93 = let_91;
      const int16_t let_94 = let_20_delayed_288;
      const int16_t let_95 = let_94;
      const int16_t let_96 = let_94;
      const int16_t let_97 = let_22_delayed_288;
      const int16_t let_98 = let_97;
      const int16_t let_99 = let_97;
      const int16_t let_100 = let_24_delayed_288;
      const int16_t let_101 = let_100;
      const int16_t let_102 = let_100;
      const int16_t let_103 = let_26_delayed_288;
      const int16_t let_104 = let_103;
      const int16_t let_105 = let_103;
      const int16_t let_106 = let_28_delayed_288;
      const int16_t let_107 = let_106;
      const int16_t let_108 = let_106;
      const int16_t let_109 = let_30_delayed_288;
      const int16_t let_110 = let_109;
      const int16_t let_111 = let_109;
      const int16_t let_112 = let_32_delayed_288;
      const int16_t let_113 = let_112;
      const int16_t let_114 = let_112;
      const int16_t let_115 = let_34_delayed_288;
      const int16_t let_116 = let_115;
      const int16_t let_117 = let_115;
      const int16_t let_118 = let_36_delayed_288;
      const int16_t let_119 = let_118;
      const int16_t let_120 = let_118;
      const int16_t let_121 = let_38_delayed_288;
      const int16_t let_122 = let_121;
      const int16_t let_123 = let_121;
      const int16_t let_124 = let_40_delayed_288;
      const int16_t let_125 = let_124;
      const int16_t let_126 = let_124;
      const int16_t let_127 = let_42_delayed_288;
      const int16_t let_128 = let_127;
      const int16_t let_129 = let_127;
      const int16_t let_130 = let_44_delayed_288;
      const int16_t let_131 = let_130;
      const int16_t let_132 = let_130;
      const int16_t let_133 = let_46_delayed_288;
      const int16_t let_134 = let_133;
      const int16_t let_135 = let_133;
      const int16_t let_136 = let_48_delayed_288;
      const int16_t let_137 = let_136;
      const int16_t let_138 = let_136;
      const int16_t let_139 = let_50_delayed_288;
      const int16_t let_140 = let_139;
      const int16_t let_141 = let_139;
      const int16_t let_142 = let_52_delayed_288;
      const int16_t let_143 = let_142;
      const int16_t let_144 = let_142;
      const int16_t let_145 = let_54_delayed_288;
      const int16_t let_146 = let_145;
      const int16_t let_147 = let_145;
      const int16_t let_148 = let_56_delayed_288;
      const int16_t let_149 = let_148;
      const int16_t let_150 = let_148;
      const int16_t let_151 = let_58_delayed_288;
      const int16_t let_152 = let_151;
      const int16_t let_153 = let_151;
      const int16_t let_154 = let_60_delayed_288;
      const int16_t let_155 = let_154;
      const int16_t let_156 = let_154;
      const int16_t let_157 = let_62_delayed_288;
      const int16_t let_158 = let_157;
      const int16_t let_159 = let_157;
      const int16_t let_160 = let_65_delayed_32;
      const int16_t let_161 = let_160;
      const int16_t let_162 = (int16_t)(std::min(let_161, let_1));
      const int16_t let_163 = let_162;
      const int16_t let_164 = let_162;
      const int16_t let_165 = let_68_delayed_32;
      const int16_t let_166 = let_165;
      const int16_t let_167 = (int16_t)(std::min(let_166, let_3));
      const int16_t let_168 = let_167;
      const int16_t let_169 = let_167;
      const int16_t let_170 = let_71_delayed_32;
      const int16_t let_171 = let_170;
      const int16_t let_172 = (int16_t)(std::min(let_171, let_5));
      const int16_t let_173 = let_172;
      const int16_t let_174 = let_172;
      const int16_t let_175 = let_74_delayed_32;
      const int16_t let_176 = let_175;
      const int16_t let_177 = (int16_t)(std::min(let_176, let_7));
      const int16_t let_178 = let_177;
      const int16_t let_179 = let_177;
      const int16_t let_180 = let_77_delayed_32;
      const int16_t let_181 = let_180;
      const int16_t let_182 = (int16_t)(std::min(let_181, let_9));
      const int16_t let_183 = let_182;
      const int16_t let_184 = let_182;
      const int16_t let_185 = let_80_delayed_32;
      const int16_t let_186 = let_185;
      const int16_t let_187 = (int16_t)(std::min(let_186, let_11));
      const int16_t let_188 = let_187;
      const int16_t let_189 = let_187;
      const int16_t let_190 = let_83_delayed_32;
      const int16_t let_191 = let_190;
      const int16_t let_192 = (int16_t)(std::min(let_191, let_13));
      const int16_t let_193 = let_192;
      const int16_t let_194 = let_192;
      const int16_t let_195 = let_86_delayed_32;
      const int16_t let_196 = let_195;
      const int16_t let_197 = (int16_t)(std::min(let_196, let_15));
      const int16_t let_198 = let_197;
      const int16_t let_199 = let_197;
      const int16_t let_200 = let_89_delayed_32;
      const int16_t let_201 = let_200;
      const int16_t let_202 = (int16_t)(std::min(let_201, let_17));
      const int16_t let_203 = let_202;
      const int16_t let_204 = let_202;
      const int16_t let_205 = let_92_delayed_32;
      const int16_t let_206 = let_205;
      const int16_t let_207 = (int16_t)(std::min(let_206, let_19));
      const int16_t let_208 = let_207;
      const int16_t let_209 = let_207;
      const int16_t let_210 = let_95_delayed_32;
      const int16_t let_211 = let_210;
      const int16_t let_212 = (int16_t)(std::min(let_211, let_21));
      const int16_t let_213 = let_212;
      const int16_t let_214 = let_212;
      const int16_t let_215 = let_98_delayed_32;
      const int16_t let_216 = let_215;
      const int16_t let_217 = (int16_t)(std::min(let_216, let_23));
      const int16_t let_218 = let_217;
      const int16_t let_219 = let_217;
      const int16_t let_220 = let_101_delayed_32;
      const int16_t let_221 = let_220;
      const int16_t let_222 = (int16_t)(std::min(let_221, let_25));
      const int16_t let_223 = let_222;
      const int16_t let_224 = let_222;
      const int16_t let_225 = let_104_delayed_32;
      const int16_t let_226 = let_225;
      const int16_t let_227 = (int16_t)(std::min(let_226, let_27));
      const int16_t let_228 = let_227;
      const int16_t let_229 = let_227;
      const int16_t let_230 = let_107_delayed_32;
      const int16_t let_231 = let_230;
      const int16_t let_232 = (int16_t)(std::min(let_231, let_29));
      const int16_t let_233 = let_232;
      const int16_t let_234 = let_232;
      const int16_t let_235 = let_110_delayed_32;
      const int16_t let_236 = let_235;
      const int16_t let_237 = (int16_t)(std::min(let_236, let_31));
      const int16_t let_238 = let_237;
      const int16_t let_239 = let_237;
      const int16_t let_240 = let_113_delayed_32;
      const int16_t let_241 = let_240;
      const int16_t let_242 = (int16_t)(std::min(let_241, let_33));
      const int16_t let_243 = let_242;
      const int16_t let_244 = let_242;
      const int16_t let_245 = let_116_delayed_32;
      const int16_t let_246 = let_245;
      const int16_t let_247 = (int16_t)(std::min(let_246, let_35));
      const int16_t let_248 = let_247;
      const int16_t let_249 = let_247;
      const int16_t let_250 = let_119_delayed_32;
      const int16_t let_251 = let_250;
      const int16_t let_252 = (int16_t)(std::min(let_251, let_37));
      const int16_t let_253 = let_252;
      const int16_t let_254 = let_252;
      const int16_t let_255 = let_122_delayed_32;
      const int16_t let_256 = let_255;
      const int16_t let_257 = (int16_t)(std::min(let_256, let_39));
      const int16_t let_258 = let_257;
      const int16_t let_259 = let_257;
      const int16_t let_260 = let_125_delayed_32;
      const int16_t let_261 = let_260;
      const int16_t let_262 = (int16_t)(std::min(let_261, let_41));
      const int16_t let_263 = let_262;
      const int16_t let_264 = let_262;
      const int16_t let_265 = let_128_delayed_32;
      const int16_t let_266 = let_265;
      const int16_t let_267 = (int16_t)(std::min(let_266, let_43));
      const int16_t let_268 = let_267;
      const int16_t let_269 = let_267;
      const int16_t let_270 = let_131_delayed_32;
      const int16_t let_271 = let_270;
      const int16_t let_272 = (int16_t)(std::min(let_271, let_45));
      const int16_t let_273 = let_272;
      const int16_t let_274 = let_272;
      const int16_t let_275 = let_134_delayed_32;
      const int16_t let_276 = let_275;
      const int16_t let_277 = (int16_t)(std::min(let_276, let_47));
      const int16_t let_278 = let_277;
      const int16_t let_279 = let_277;
      const int16_t let_280 = let_137_delayed_32;
      const int16_t let_281 = let_280;
      const int16_t let_282 = (int16_t)(std::min(let_281, let_49));
      const int16_t let_283 = let_282;
      const int16_t let_284 = let_282;
      const int16_t let_285 = let_140_delayed_32;
      const int16_t let_286 = let_285;
      const int16_t let_287 = (int16_t)(std::min(let_286, let_51));
      const int16_t let_288 = let_287;
      const int16_t let_289 = let_287;
      const int16_t let_290 = let_143_delayed_32;
      const int16_t let_291 = let_290;
      const int16_t let_292 = (int16_t)(std::min(let_291, let_53));
      const int16_t let_293 = let_292;
      const int16_t let_294 = let_292;
      const int16_t let_295 = let_146_delayed_32;
      const int16_t let_296 = let_295;
      const int16_t let_297 = (int16_t)(std::min(let_296, let_55));
      const int16_t let_298 = let_297;
      const int16_t let_299 = let_297;
      const int16_t let_300 = let_149_delayed_32;
      const int16_t let_301 = let_300;
      const int16_t let_302 = (int16_t)(std::min(let_301, let_57));
      const int16_t let_303 = let_302;
      const int16_t let_304 = let_302;
      const int16_t let_305 = let_152_delayed_32;
      const int16_t let_306 = let_305;
      const int16_t let_307 = (int16_t)(std::min(let_306, let_59));
      const int16_t let_308 = let_307;
      const int16_t let_309 = let_307;
      const int16_t let_310 = let_155_delayed_32;
      const int16_t let_311 = let_310;
      const int16_t let_312 = (int16_t)(std::min(let_311, let_61));
      const int16_t let_313 = let_312;
      const int16_t let_314 = let_312;
      const int16_t let_315 = let_158_delayed_32;
      const int16_t let_316 = let_315;
      const int16_t let_317 = (int16_t)(std::min(let_316, let_63));
      const int16_t let_318 = let_317;
      const int16_t let_319 = let_317;
      const int16_t let_320 = let_163_delayed_96;
      const int16_t let_321 = let_320;
      const int16_t let_322 = let_320;
      const int16_t let_323 = let_168_delayed_96;
      const int16_t let_324 = let_323;
      const int16_t let_325 = let_323;
      const int16_t let_326 = let_173_delayed_96;
      const int16_t let_327 = let_326;
      const int16_t let_328 = let_326;
      const int16_t let_329 = let_178_delayed_96;
      const int16_t let_330 = let_329;
      const int16_t let_331 = let_329;
      const int16_t let_332 = let_183_delayed_96;
      const int16_t let_333 = let_332;
      const int16_t let_334 = let_332;
      const int16_t let_335 = let_188_delayed_96;
      const int16_t let_336 = let_335;
      const int16_t let_337 = let_335;
      const int16_t let_338 = let_193_delayed_96;
      const int16_t let_339 = let_338;
      const int16_t let_340 = let_338;
      const int16_t let_341 = let_198_delayed_96;
      const int16_t let_342 = let_341;
      const int16_t let_343 = let_341;
      const int16_t let_344 = let_203_delayed_96;
      const int16_t let_345 = let_344;
      const int16_t let_346 = let_344;
      const int16_t let_347 = let_208_delayed_96;
      const int16_t let_348 = let_347;
      const int16_t let_349 = let_347;
      const int16_t let_350 = let_213_delayed_96;
      const int16_t let_351 = let_350;
      const int16_t let_352 = let_350;
      const int16_t let_353 = let_218_delayed_96;
      const int16_t let_354 = let_353;
      const int16_t let_355 = let_353;
      const int16_t let_356 = let_223_delayed_96;
      const int16_t let_357 = let_356;
      const int16_t let_358 = let_356;
      const int16_t let_359 = let_228_delayed_96;
      const int16_t let_360 = let_359;
      const int16_t let_361 = let_359;
      const int16_t let_362 = let_233_delayed_96;
      const int16_t let_363 = let_362;
      const int16_t let_364 = let_362;
      const int16_t let_365 = let_238_delayed_96;
      const int16_t let_366 = let_365;
      const int16_t let_367 = let_365;
      const int16_t let_368 = let_243_delayed_96;
      const int16_t let_369 = let_368;
      const int16_t let_370 = let_368;
      const int16_t let_371 = let_248_delayed_96;
      const int16_t let_372 = let_371;
      const int16_t let_373 = let_371;
      const int16_t let_374 = let_253_delayed_96;
      const int16_t let_375 = let_374;
      const int16_t let_376 = let_374;
      const int16_t let_377 = let_258_delayed_96;
      const int16_t let_378 = let_377;
      const int16_t let_379 = let_377;
      const int16_t let_380 = let_263_delayed_96;
      const int16_t let_381 = let_380;
      const int16_t let_382 = let_380;
      const int16_t let_383 = let_268_delayed_96;
      const int16_t let_384 = let_383;
      const int16_t let_385 = let_383;
      const int16_t let_386 = let_273_delayed_96;
      const int16_t let_387 = let_386;
      const int16_t let_388 = let_386;
      const int16_t let_389 = let_278_delayed_96;
      const int16_t let_390 = let_389;
      const int16_t let_391 = let_389;
      const int16_t let_392 = let_283_delayed_96;
      const int16_t let_393 = let_392;
      const int16_t let_394 = let_392;
      const int16_t let_395 = let_288_delayed_96;
      const int16_t let_396 = let_395;
      const int16_t let_397 = let_395;
      const int16_t let_398 = let_293_delayed_96;
      const int16_t let_399 = let_398;
      const int16_t let_400 = let_398;
      const int16_t let_401 = let_298_delayed_96;
      const int16_t let_402 = let_401;
      const int16_t let_403 = let_401;
      const int16_t let_404 = let_303_delayed_96;
      const int16_t let_405 = let_404;
      const int16_t let_406 = let_404;
      const int16_t let_407 = let_308_delayed_96;
      const int16_t let_408 = let_407;
      const int16_t let_409 = let_407;
      const int16_t let_410 = let_313_delayed_96;
      const int16_t let_411 = let_410;
      const int16_t let_412 = let_410;
      const int16_t let_413 = let_318_delayed_96;
      const int16_t let_414 = let_413;
      const int16_t let_415 = let_413;
      const int16_t let_416 = let_321_delayed_96;
      const int16_t let_417 = let_416;
      const int16_t let_418 = (int16_t)(std::min(let_417, std::min(let_164, let_322)));
      const int16_t let_419 = let_418;
      const int16_t let_420 = let_418;
      const int16_t let_421 = let_324_delayed_96;
      const int16_t let_422 = let_421;
      const int16_t let_423 = (int16_t)(std::min(let_422, std::min(let_169, let_325)));
      const int16_t let_424 = let_423;
      const int16_t let_425 = let_423;
      const int16_t let_426 = let_327_delayed_96;
      const int16_t let_427 = let_426;
      const int16_t let_428 = (int16_t)(std::min(let_427, std::min(let_174, let_328)));
      const int16_t let_429 = let_428;
      const int16_t let_430 = let_428;
      const int16_t let_431 = let_330_delayed_96;
      const int16_t let_432 = let_431;
      const int16_t let_433 = (int16_t)(std::min(let_432, std::min(let_179, let_331)));
      const int16_t let_434 = let_433;
      const int16_t let_435 = let_433;
      const int16_t let_436 = let_333_delayed_96;
      const int16_t let_437 = let_436;
      const int16_t let_438 = (int16_t)(std::min(let_437, std::min(let_184, let_334)));
      const int16_t let_439 = let_438;
      const int16_t let_440 = let_438;
      const int16_t let_441 = let_336_delayed_96;
      const int16_t let_442 = let_441;
      const int16_t let_443 = (int16_t)(std::min(let_442, std::min(let_189, let_337)));
      const int16_t let_444 = let_443;
      const int16_t let_445 = let_443;
      const int16_t let_446 = let_339_delayed_96;
      const int16_t let_447 = let_446;
      const int16_t let_448 = (int16_t)(std::min(let_447, std::min(let_194, let_340)));
      const int16_t let_449 = let_448;
      const int16_t let_450 = let_448;
      const int16_t let_451 = let_342_delayed_96;
      const int16_t let_452 = let_451;
      const int16_t let_453 = (int16_t)(std::min(let_452, std::min(let_199, let_343)));
      const int16_t let_454 = let_453;
      const int16_t let_455 = let_453;
      const int16_t let_456 = let_345_delayed_96;
      const int16_t let_457 = let_456;
      const int16_t let_458 = (int16_t)(std::min(let_457, std::min(let_204, let_346)));
      const int16_t let_459 = let_458;
      const int16_t let_460 = let_458;
      const int16_t let_461 = let_348_delayed_96;
      const int16_t let_462 = let_461;
      const int16_t let_463 = (int16_t)(std::min(let_462, std::min(let_209, let_349)));
      const int16_t let_464 = let_463;
      const int16_t let_465 = let_463;
      const int16_t let_466 = let_351_delayed_96;
      const int16_t let_467 = let_466;
      const int16_t let_468 = (int16_t)(std::min(let_467, std::min(let_214, let_352)));
      const int16_t let_469 = let_468;
      const int16_t let_470 = let_468;
      const int16_t let_471 = let_354_delayed_96;
      const int16_t let_472 = let_471;
      const int16_t let_473 = (int16_t)(std::min(let_472, std::min(let_219, let_355)));
      const int16_t let_474 = let_473;
      const int16_t let_475 = let_473;
      const int16_t let_476 = let_357_delayed_96;
      const int16_t let_477 = let_476;
      const int16_t let_478 = (int16_t)(std::min(let_477, std::min(let_224, let_358)));
      const int16_t let_479 = let_478;
      const int16_t let_480 = let_478;
      const int16_t let_481 = let_360_delayed_96;
      const int16_t let_482 = let_481;
      const int16_t let_483 = (int16_t)(std::min(let_482, std::min(let_229, let_361)));
      const int16_t let_484 = let_483;
      const int16_t let_485 = let_483;
      const int16_t let_486 = let_363_delayed_96;
      const int16_t let_487 = let_486;
      const int16_t let_488 = (int16_t)(std::min(let_487, std::min(let_234, let_364)));
      const int16_t let_489 = let_488;
      const int16_t let_490 = let_488;
      const int16_t let_491 = let_366_delayed_96;
      const int16_t let_492 = let_491;
      const int16_t let_493 = (int16_t)(std::min(let_492, std::min(let_239, let_367)));
      const int16_t let_494 = let_493;
      const int16_t let_495 = let_493;
      const int16_t let_496 = let_369_delayed_96;
      const int16_t let_497 = let_496;
      const int16_t let_498 = (int16_t)(std::min(let_497, std::min(let_244, let_370)));
      const int16_t let_499 = let_498;
      const int16_t let_500 = let_498;
      const int16_t let_501 = let_372_delayed_96;
      const int16_t let_502 = let_501;
      const int16_t let_503 = (int16_t)(std::min(let_502, std::min(let_249, let_373)));
      const int16_t let_504 = let_503;
      const int16_t let_505 = let_503;
      const int16_t let_506 = let_375_delayed_96;
      const int16_t let_507 = let_506;
      const int16_t let_508 = (int16_t)(std::min(let_507, std::min(let_254, let_376)));
      const int16_t let_509 = let_508;
      const int16_t let_510 = let_508;
      const int16_t let_511 = let_378_delayed_96;
      const int16_t let_512 = let_511;
      const int16_t let_513 = (int16_t)(std::min(let_512, std::min(let_259, let_379)));
      const int16_t let_514 = let_513;
      const int16_t let_515 = let_513;
      const int16_t let_516 = let_381_delayed_96;
      const int16_t let_517 = let_516;
      const int16_t let_518 = (int16_t)(std::min(let_517, std::min(let_264, let_382)));
      const int16_t let_519 = let_518;
      const int16_t let_520 = let_518;
      const int16_t let_521 = let_384_delayed_96;
      const int16_t let_522 = let_521;
      const int16_t let_523 = (int16_t)(std::min(let_522, std::min(let_269, let_385)));
      const int16_t let_524 = let_523;
      const int16_t let_525 = let_523;
      const int16_t let_526 = let_387_delayed_96;
      const int16_t let_527 = let_526;
      const int16_t let_528 = (int16_t)(std::min(let_527, std::min(let_274, let_388)));
      const int16_t let_529 = let_528;
      const int16_t let_530 = let_528;
      const int16_t let_531 = let_390_delayed_96;
      const int16_t let_532 = let_531;
      const int16_t let_533 = (int16_t)(std::min(let_532, std::min(let_279, let_391)));
      const int16_t let_534 = let_533;
      const int16_t let_535 = let_533;
      const int16_t let_536 = let_393_delayed_96;
      const int16_t let_537 = let_536;
      const int16_t let_538 = (int16_t)(std::min(let_537, std::min(let_284, let_394)));
      const int16_t let_539 = let_538;
      const int16_t let_540 = let_538;
      const int16_t let_541 = let_396_delayed_96;
      const int16_t let_542 = let_541;
      const int16_t let_543 = (int16_t)(std::min(let_542, std::min(let_289, let_397)));
      const int16_t let_544 = let_543;
      const int16_t let_545 = let_543;
      const int16_t let_546 = let_399_delayed_96;
      const int16_t let_547 = let_546;
      const int16_t let_548 = (int16_t)(std::min(let_547, std::min(let_294, let_400)));
      const int16_t let_549 = let_548;
      const int16_t let_550 = let_548;
      const int16_t let_551 = let_402_delayed_96;
      const int16_t let_552 = let_551;
      const int16_t let_553 = (int16_t)(std::min(let_552, std::min(let_299, let_403)));
      const int16_t let_554 = let_553;
      const int16_t let_555 = let_553;
      const int16_t let_556 = let_405_delayed_96;
      const int16_t let_557 = let_556;
      const int16_t let_558 = (int16_t)(std::min(let_557, std::min(let_304, let_406)));
      const int16_t let_559 = let_558;
      const int16_t let_560 = let_558;
      const int16_t let_561 = let_408_delayed_96;
      const int16_t let_562 = let_561;
      const int16_t let_563 = (int16_t)(std::min(let_562, std::min(let_309, let_409)));
      const int16_t let_564 = let_563;
      const int16_t let_565 = let_563;
      const int16_t let_566 = let_411_delayed_96;
      const int16_t let_567 = let_566;
      const int16_t let_568 = (int16_t)(std::min(let_567, std::min(let_314, let_412)));
      const int16_t let_569 = let_568;
      const int16_t let_570 = let_568;
      const int16_t let_571 = let_414_delayed_96;
      const int16_t let_572 = let_571;
      const int16_t let_573 = (int16_t)(std::min(let_572, std::min(let_319, let_415)));
      const int16_t let_574 = let_573;
      const int16_t let_575 = let_573;
      const int16_t let_576 = let_419_delayed_32;
      const int16_t let_577 = let_576;
      const int16_t let_578 = let_576;
      const int16_t let_579 = let_424_delayed_32;
      const int16_t let_580 = let_579;
      const int16_t let_581 = let_579;
      const int16_t let_582 = let_429_delayed_32;
      const int16_t let_583 = let_582;
      const int16_t let_584 = let_582;
      const int16_t let_585 = let_434_delayed_32;
      const int16_t let_586 = let_585;
      const int16_t let_587 = let_585;
      const int16_t let_588 = let_439_delayed_32;
      const int16_t let_589 = let_588;
      const int16_t let_590 = let_588;
      const int16_t let_591 = let_444_delayed_32;
      const int16_t let_592 = let_591;
      const int16_t let_593 = let_591;
      const int16_t let_594 = let_449_delayed_32;
      const int16_t let_595 = let_594;
      const int16_t let_596 = let_594;
      const int16_t let_597 = let_454_delayed_32;
      const int16_t let_598 = let_597;
      const int16_t let_599 = let_597;
      const int16_t let_600 = let_459_delayed_32;
      const int16_t let_601 = let_600;
      const int16_t let_602 = let_600;
      const int16_t let_603 = let_464_delayed_32;
      const int16_t let_604 = let_603;
      const int16_t let_605 = let_603;
      const int16_t let_606 = let_469_delayed_32;
      const int16_t let_607 = let_606;
      const int16_t let_608 = let_606;
      const int16_t let_609 = let_474_delayed_32;
      const int16_t let_610 = let_609;
      const int16_t let_611 = let_609;
      const int16_t let_612 = let_479_delayed_32;
      const int16_t let_613 = let_612;
      const int16_t let_614 = let_612;
      const int16_t let_615 = let_484_delayed_32;
      const int16_t let_616 = let_615;
      const int16_t let_617 = let_615;
      const int16_t let_618 = let_489_delayed_32;
      const int16_t let_619 = let_618;
      const int16_t let_620 = let_618;
      const int16_t let_621 = let_494_delayed_32;
      const int16_t let_622 = let_621;
      const int16_t let_623 = let_621;
      const int16_t let_624 = let_499_delayed_32;
      const int16_t let_625 = let_624;
      const int16_t let_626 = let_624;
      const int16_t let_627 = let_504_delayed_32;
      const int16_t let_628 = let_627;
      const int16_t let_629 = let_627;
      const int16_t let_630 = let_509_delayed_32;
      const int16_t let_631 = let_630;
      const int16_t let_632 = let_630;
      const int16_t let_633 = let_514_delayed_32;
      const int16_t let_634 = let_633;
      const int16_t let_635 = let_633;
      const int16_t let_636 = let_519_delayed_32;
      const int16_t let_637 = let_636;
      const int16_t let_638 = let_636;
      const int16_t let_639 = let_524_delayed_32;
      const int16_t let_640 = let_639;
      const int16_t let_641 = let_639;
      const int16_t let_642 = let_529_delayed_32;
      const int16_t let_643 = let_642;
      const int16_t let_644 = let_642;
      const int16_t let_645 = let_534_delayed_32;
      const int16_t let_646 = let_645;
      const int16_t let_647 = let_645;
      const int16_t let_648 = let_539_delayed_32;
      const int16_t let_649 = let_648;
      const int16_t let_650 = let_648;
      const int16_t let_651 = let_544_delayed_32;
      const int16_t let_652 = let_651;
      const int16_t let_653 = let_651;
      const int16_t let_654 = let_549_delayed_32;
      const int16_t let_655 = let_654;
      const int16_t let_656 = let_654;
      const int16_t let_657 = let_554_delayed_32;
      const int16_t let_658 = let_657;
      const int16_t let_659 = let_657;
      const int16_t let_660 = let_559_delayed_32;
      const int16_t let_661 = let_660;
      const int16_t let_662 = let_660;
      const int16_t let_663 = let_564_delayed_32;
      const int16_t let_664 = let_663;
      const int16_t let_665 = let_663;
      const int16_t let_666 = let_569_delayed_32;
      const int16_t let_667 = let_666;
      const int16_t let_668 = let_666;
      const int16_t let_669 = let_574_delayed_32;
      const int16_t let_670 = let_669;
      const int16_t let_671 = let_669;
      const int16_t let_672 = let_577_delayed_32;
      const int16_t let_673 = let_672;
      const int16_t let_674 = (int16_t)(std::min(std::min(let_673, let_578), std::min(let_420, let_66)));
      const int16_t let_675 = let_674;
      const int16_t let_676 = let_674;
      const int16_t let_677 = let_675_delayed_1;
      const int16_t let_678 = let_677;
      const int16_t let_679 = let_677;
      const int16_t let_680 = let_580_delayed_32;
      const int16_t let_681 = let_680;
      const int16_t let_682 = (int16_t)(std::min(std::min(let_681, let_581), std::min(let_425, let_69)));
      const int16_t let_683 = let_682;
      const int16_t let_684 = let_682;
      const int16_t let_685 = let_683_delayed_1;
      const int16_t let_686 = let_685;
      const int16_t let_687 = let_685;
      const int16_t let_688 = let_583_delayed_32;
      const int16_t let_689 = let_688;
      const int16_t let_690 = (int16_t)(std::min(std::min(let_689, let_584), std::min(let_430, let_72)));
      const int16_t let_691 = let_690;
      const int16_t let_692 = let_690;
      const int16_t let_693 = let_691_delayed_1;
      const int16_t let_694 = let_693;
      const int16_t let_695 = let_693;
      const int16_t let_696 = let_586_delayed_32;
      const int16_t let_697 = let_696;
      const int16_t let_698 = (int16_t)(std::min(std::min(let_697, let_587), std::min(let_435, let_75)));
      const int16_t let_699 = let_698;
      const int16_t let_700 = let_698;
      const int16_t let_701 = let_699_delayed_1;
      const int16_t let_702 = let_701;
      const int16_t let_703 = let_701;
      const int16_t let_704 = let_589_delayed_32;
      const int16_t let_705 = let_704;
      const int16_t let_706 = (int16_t)(std::min(std::min(let_705, let_590), std::min(let_440, let_78)));
      const int16_t let_707 = let_706;
      const int16_t let_708 = let_706;
      const int16_t let_709 = let_707_delayed_1;
      const int16_t let_710 = let_709;
      const int16_t let_711 = let_709;
      const int16_t let_712 = let_592_delayed_32;
      const int16_t let_713 = let_712;
      const int16_t let_714 = (int16_t)(std::min(std::min(let_713, let_593), std::min(let_445, let_81)));
      const int16_t let_715 = let_714;
      const int16_t let_716 = let_714;
      const int16_t let_717 = let_715_delayed_1;
      const int16_t let_718 = let_717;
      const int16_t let_719 = let_717;
      const int16_t let_720 = let_595_delayed_32;
      const int16_t let_721 = let_720;
      const int16_t let_722 = (int16_t)(std::min(std::min(let_721, let_596), std::min(let_450, let_84)));
      const int16_t let_723 = let_722;
      const int16_t let_724 = let_722;
      const int16_t let_725 = let_723_delayed_1;
      const int16_t let_726 = let_725;
      const int16_t let_727 = let_725;
      const int16_t let_728 = let_598_delayed_32;
      const int16_t let_729 = let_728;
      const int16_t let_730 = (int16_t)(std::min(std::min(let_729, let_599), std::min(let_455, let_87)));
      const int16_t let_731 = let_730;
      const int16_t let_732 = let_730;
      const int16_t let_733 = let_731_delayed_1;
      const int16_t let_734 = let_733;
      const int16_t let_735 = let_733;
      const int16_t let_736 = let_601_delayed_32;
      const int16_t let_737 = let_736;
      const int16_t let_738 = (int16_t)(std::min(std::min(let_737, let_602), std::min(let_460, let_90)));
      const int16_t let_739 = let_738;
      const int16_t let_740 = let_738;
      const int16_t let_741 = let_739_delayed_1;
      const int16_t let_742 = let_741;
      const int16_t let_743 = let_741;
      const int16_t let_744 = let_604_delayed_32;
      const int16_t let_745 = let_744;
      const int16_t let_746 = (int16_t)(std::min(std::min(let_745, let_605), std::min(let_465, let_93)));
      const int16_t let_747 = let_746;
      const int16_t let_748 = let_746;
      const int16_t let_749 = let_746;
      const int16_t let_750 = let_747_delayed_1;
      const int16_t let_751 = let_750;
      const int16_t let_752 = let_607_delayed_32;
      const int16_t let_753 = let_752;
      const int16_t let_754 = (int16_t)(std::min(std::min(let_753, let_608), std::min(let_470, let_96)));
      const int16_t let_755 = let_754;
      const int16_t let_756 = let_754;
      const int16_t let_757 = let_754;
      const int16_t let_758 = (int16_t)(std::min(let_755, let_676));
      const int16_t let_759 = let_758;
      const int16_t let_760 = let_758;
      const int16_t let_761 = let_759_delayed_1;
      const int16_t let_762 = let_761;
      const int16_t let_763 = let_761;
      const int16_t let_764 = let_610_delayed_32;
      const int16_t let_765 = let_764;
      const int16_t let_766 = (int16_t)(std::min(std::min(let_765, let_611), std::min(let_475, let_99)));
      const int16_t let_767 = let_766;
      const int16_t let_768 = let_766;
      const int16_t let_769 = let_766;
      const int16_t let_770 = (int16_t)(std::min(let_767, let_684));
      const int16_t let_771 = let_770;
      const int16_t let_772 = let_770;
      const int16_t let_773 = let_771_delayed_1;
      const int16_t let_774 = let_773;
      const int16_t let_775 = let_773;
      const int16_t let_776 = let_613_delayed_32;
      const int16_t let_777 = let_776;
      const int16_t let_778 = (int16_t)(std::min(std::min(let_777, let_614), std::min(let_480, let_102)));
      const int16_t let_779 = let_778;
      const int16_t let_780 = let_778;
      const int16_t let_781 = let_778;
      const int16_t let_782 = (int16_t)(std::min(let_779, let_692));
      const int16_t let_783 = let_782;
      const int16_t let_784 = let_782;
      const int16_t let_785 = let_783_delayed_1;
      const int16_t let_786 = let_785;
      const int16_t let_787 = let_785;
      const int16_t let_788 = let_616_delayed_32;
      const int16_t let_789 = let_788;
      const int16_t let_790 = (int16_t)(std::min(std::min(let_789, let_617), std::min(let_485, let_105)));
      const int16_t let_791 = let_790;
      const int16_t let_792 = let_790;
      const int16_t let_793 = let_790;
      const int16_t let_794 = (int16_t)(std::min(let_791, let_700));
      const int16_t let_795 = let_794;
      const int16_t let_796 = let_794;
      const int16_t let_797 = let_794;
      const int16_t let_798 = let_795_delayed_1;
      const int16_t let_799 = let_798;
      const int16_t let_800 = let_619_delayed_32;
      const int16_t let_801 = let_800;
      const int16_t let_802 = (int16_t)(std::min(std::min(let_801, let_620), std::min(let_490, let_108)));
      const int16_t let_803 = let_802;
      const int16_t let_804 = let_802;
      const int16_t let_805 = let_802;
      const int16_t let_806 = (int16_t)(std::min(let_803, let_708));
      const int16_t let_807 = let_806;
      const int16_t let_808 = let_806;
      const int16_t let_809 = let_806;
      const int16_t let_810 = let_807_delayed_1;
      const int16_t let_811 = let_810;
      const int16_t let_812 = let_622_delayed_32;
      const int16_t let_813 = let_812;
      const int16_t let_814 = (int16_t)(std::min(std::min(let_813, let_623), std::min(let_495, let_111)));
      const int16_t let_815 = let_814;
      const int16_t let_816 = let_814;
      const int16_t let_817 = let_814;
      const int16_t let_818 = (int16_t)(std::min(let_815, let_716));
      const int16_t let_819 = let_818;
      const int16_t let_820 = let_818;
      const int16_t let_821 = let_818;
      const int16_t let_822 = let_819_delayed_1;
      const int16_t let_823 = let_822;
      const int16_t let_824 = let_625_delayed_32;
      const int16_t let_825 = let_824;
      const int16_t let_826 = (int16_t)(std::min(std::min(let_825, let_626), std::min(let_500, let_114)));
      const int16_t let_827 = let_826;
      const int16_t let_828 = let_826;
      const int16_t let_829 = let_826;
      const int16_t let_830 = (int16_t)(std::min(let_827, let_724));
      const int16_t let_831 = let_830;
      const int16_t let_832 = let_830;
      const int16_t let_833 = let_830;
      const int16_t let_834 = (int16_t)(std::min(let_831, std::min(let_760, let_796)));
      const int16_t let_835 = let_628_delayed_32;
      const int16_t let_836 = let_835;
      const int16_t let_837 = (int16_t)(std::min(std::min(let_836, let_629), std::min(let_505, let_117)));
      const int16_t let_838 = let_837;
      const int16_t let_839 = let_837;
      const int16_t let_840 = let_837;
      const int16_t let_841 = (int16_t)(std::min(let_838, let_732));
      const int16_t let_842 = let_841;
      const int16_t let_843 = let_841;
      const int16_t let_844 = let_841;
      const int16_t let_845 = (int16_t)(std::min(let_842, std::min(let_772, let_808)));
      const int16_t let_846 = let_631_delayed_32;
      const int16_t let_847 = let_846;
      const int16_t let_848 = (int16_t)(std::min(std::min(let_847, let_632), std::min(let_510, let_120)));
      const int16_t let_849 = let_848;
      const int16_t let_850 = let_848;
      const int16_t let_851 = let_848;
      const int16_t let_852 = (int16_t)(std::min(let_849, let_740));
      const int16_t let_853 = let_852;
      const int16_t let_854 = let_852;
      const int16_t let_855 = let_852;
      const int16_t let_856 = (int16_t)(std::min(let_853, std::min(let_784, let_820)));
      const int16_t let_857 = let_634_delayed_32;
      const int16_t let_858 = let_857;
      const int16_t let_859 = (int16_t)(std::min(std::min(let_858, let_635), std::min(let_515, let_123)));
      const int16_t let_860 = let_859;
      const int16_t let_861 = let_859;
      const int16_t let_862 = let_859;
      const int16_t let_863 = (int16_t)(std::min(let_860, let_748));
      const int16_t let_864 = let_863;
      const int16_t let_865 = let_863;
      const int16_t let_866 = let_863;
      const int16_t let_867 = (int16_t)(std::min(let_864, std::min(let_797, let_832)));
      const int16_t let_868 = let_637_delayed_32;
      const int16_t let_869 = let_868;
      const int16_t let_870 = (int16_t)(std::min(std::min(let_869, let_638), std::min(let_520, let_126)));
      const int16_t let_871 = let_870;
      const int16_t let_872 = let_870;
      const int16_t let_873 = let_870;
      const int16_t let_874 = (int16_t)(std::min(let_871, let_756));
      const int16_t let_875 = let_874;
      const int16_t let_876 = let_874;
      const int16_t let_877 = let_874;
      const int16_t let_878 = (int16_t)(std::min(let_875, std::min(let_809, let_843)));
      const int16_t let_879 = let_640_delayed_32;
      const int16_t let_880 = let_879;
      const int16_t let_881 = (int16_t)(std::min(std::min(let_880, let_641), std::min(let_525, let_129)));
      const int16_t let_882 = let_881;
      const int16_t let_883 = let_881;
      const int16_t let_884 = let_881;
      const int16_t let_885 = (int16_t)(std::min(let_882, let_768));
      const int16_t let_886 = let_885;
      const int16_t let_887 = let_885;
      const int16_t let_888 = let_885;
      const int16_t let_889 = (int16_t)(std::min(let_886, std::min(let_821, let_854)));
      const int16_t let_890 = let_643_delayed_32;
      const int16_t let_891 = let_890;
      const int16_t let_892 = (int16_t)(std::min(std::min(let_891, let_644), std::min(let_530, let_132)));
      const int16_t let_893 = let_892;
      const int16_t let_894 = let_892;
      const int16_t let_895 = let_892;
      const int16_t let_896 = (int16_t)(std::min(let_893, let_780));
      const int16_t let_897 = (int16_t)(std::min(let_678, let_894));
      const int16_t let_898 = let_896;
      const int16_t let_899 = let_896;
      const int16_t let_900 = let_896;
      const int16_t let_901 = let_897;
      const int16_t let_902 = let_897;
      const int16_t let_903 = let_897;
      const int16_t let_904 = (int16_t)(std::min(let_898, std::min(let_833, let_865)));
      const int16_t let_905 = let_646_delayed_32;
      const int16_t let_906 = let_905;
      const int16_t let_907 = (int16_t)(std::min(std::min(let_906, let_647), std::min(let_535, let_135)));
      const int16_t let_908 = let_907;
      const int16_t let_909 = let_907;
      const int16_t let_910 = let_907;
      const int16_t let_911 = (int16_t)(std::min(let_908, let_792));
      const int16_t let_912 = (int16_t)(std::min(let_686, let_909));
      const int16_t let_913 = let_911;
      const int16_t let_914 = let_911;
      const int16_t let_915 = let_911;
      const int16_t let_916 = let_912;
      const int16_t let_917 = let_912;
      const int16_t let_918 = let_912;
      const int16_t let_919 = (int16_t)(std::min(let_913, std::min(let_844, let_876)));
      const int16_t let_920 = let_649_delayed_32;
      const int16_t let_921 = let_920;
      const int16_t let_922 = (int16_t)(std::min(std::min(let_921, let_650), std::min(let_540, let_138)));
      const int16_t let_923 = let_922;
      const int16_t let_924 = let_922;
      const int16_t let_925 = let_922;
      const int16_t let_926 = (int16_t)(std::min(let_923, let_804));
      const int16_t let_927 = (int16_t)(std::min(let_694, let_924));
      const int16_t let_928 = let_926;
      const int16_t let_929 = let_926;
      const int16_t let_930 = let_926;
      const int16_t let_931 = let_927;
      const int16_t let_932 = let_927;
      const int16_t let_933 = let_927;
      const int16_t let_934 = (int16_t)(std::min(let_928, std::min(let_855, let_887)));
      const int16_t let_935 = let_652_delayed_32;
      const int16_t let_936 = let_935;
      const int16_t let_937 = (int16_t)(std::min(std::min(let_936, let_653), std::min(let_545, let_141)));
      const int16_t let_938 = let_937;
      const int16_t let_939 = let_937;
      const int16_t let_940 = let_937;
      const int16_t let_941 = (int16_t)(std::min(let_938, let_816));
      const int16_t let_942 = (int16_t)(std::min(let_702, let_939));
      const int16_t let_943 = let_941;
      const int16_t let_944 = let_941;
      const int16_t let_945 = let_941;
      const int16_t let_946 = let_942;
      const int16_t let_947 = let_942;
      const int16_t let_948 = let_942;
      const int16_t let_949 = (int16_t)(std::min(let_943, std::min(let_866, let_899)));
      const int16_t let_950 = let_655_delayed_32;
      const int16_t let_951 = let_950;
      const int16_t let_952 = (int16_t)(std::min(std::min(let_951, let_656), std::min(let_550, let_144)));
      const int16_t let_953 = let_952;
      const int16_t let_954 = let_952;
      const int16_t let_955 = let_952;
      const int16_t let_956 = (int16_t)(std::min(let_953, let_828));
      const int16_t let_957 = (int16_t)(std::min(let_710, let_954));
      const int16_t let_958 = let_956;
      const int16_t let_959 = let_956;
      const int16_t let_960 = let_956;
      const int16_t let_961 = let_957;
      const int16_t let_962 = let_957;
      const int16_t let_963 = let_957;
      const int16_t let_964 = (int16_t)(std::min(let_958, std::min(let_877, let_914)));
      const int16_t let_965 = let_658_delayed_32;
      const int16_t let_966 = let_965;
      const int16_t let_967 = (int16_t)(std::min(std::min(let_966, let_659), std::min(let_555, let_147)));
      const int16_t let_968 = let_967;
      const int16_t let_969 = let_967;
      const int16_t let_970 = let_967;
      const int16_t let_971 = (int16_t)(std::min(let_968, let_839));
      const int16_t let_972 = (int16_t)(std::min(let_718, let_969));
      const int16_t let_973 = let_971;
      const int16_t let_974 = let_971;
      const int16_t let_975 = let_971;
      const int16_t let_976 = let_972;
      const int16_t let_977 = let_972;
      const int16_t let_978 = let_972;
      const int16_t let_979 = (int16_t)(std::min(let_973, std::min(let_888, let_929)));
      const int16_t let_980 = let_661_delayed_32;
      const int16_t let_981 = let_980;
      const int16_t let_982 = (int16_t)(std::min(std::min(let_981, let_662), std::min(let_560, let_150)));
      const int16_t let_983 = let_982;
      const int16_t let_984 = let_982;
      const int16_t let_985 = let_982;
      const int16_t let_986 = (int16_t)(std::min(let_983, let_850));
      const int16_t let_987 = (int16_t)(std::min(let_726, let_984));
      const int16_t let_988 = let_986;
      const int16_t let_989 = let_986;
      const int16_t let_990 = let_986;
      const int16_t let_991 = let_987;
      const int16_t let_992 = let_987;
      const int16_t let_993 = let_987;
      const int16_t let_994 = (int16_t)(std::min(let_988, std::min(let_900, let_944)));
      const int16_t let_995 = (int16_t)(std::min(let_991, std::min(let_903, let_947)));
      const int16_t let_996 = let_664_delayed_32;
      const int16_t let_997 = let_996;
      const int16_t let_998 = (int16_t)(std::min(std::min(let_997, let_665), std::min(let_565, let_153)));
      const int16_t let_999 = let_998;
      const int16_t let_1000 = let_998;
      const int16_t let_1001 = let_998;
      const int16_t let_1002 = (int16_t)(std::min(let_999, let_861));
      const int16_t let_1003 = (int16_t)(std::min(let_734, let_1000));
      const int16_t let_1004 = let_1002;
      const int16_t let_1005 = let_1002;
      const int16_t let_1006 = let_1002;
      const int16_t let_1007 = let_1003;
      const int16_t let_1008 = let_1003;
      const int16_t let_1009 = let_1003;
      const int16_t let_1010 = (int16_t)(std::min(let_1004, std::min(let_915, let_959)));
      const int16_t let_1011 = (int16_t)(std::min(let_901, std::min(let_960, let_1005)));
      const int16_t let_1012 = (int16_t)(std::min(let_946, std::min(let_1006, let_902)));
      const int16_t let_1013 = (int16_t)(std::min(let_1007, std::min(let_918, let_962)));
      const int16_t let_1014 = (int16_t)(std::min(let_762, std::min(let_963, let_1008)));
      const int16_t let_1015 = (int16_t)(std::min(let_799, std::min(let_1009, let_763)));
      const int16_t let_1016 = let_667_delayed_32;
      const int16_t let_1017 = let_1016;
      const int16_t let_1018 = (int16_t)(std::min(std::min(let_1017, let_668), std::min(let_570, let_156)));
      const int16_t let_1019 = let_1018;
      const int16_t let_1020 = let_1018;
      const int16_t let_1021 = let_1018;
      const int16_t let_1022 = (int16_t)(std::min(let_1019, let_872));
      const int16_t let_1023 = (int16_t)(std::min(let_742, let_1020));
      const int16_t let_1024 = let_1022;
      const int16_t let_1025 = let_1022;
      const int16_t let_1026 = let_1022;
      const int16_t let_1027 = let_1023;
      const int16_t let_1028 = let_1023;
      const int16_t let_1029 = let_1023;
      const int16_t let_1030 = (int16_t)(std::min(let_1024, std::min(let_930, let_974)));
      const int16_t let_1031 = (int16_t)(std::min(let_916, std::min(let_975, let_1025)));
      const int16_t let_1032 = (int16_t)(std::min(let_961, std::min(let_1026, let_917)));
      const int16_t let_1033 = (int16_t)(std::min(let_1027, std::min(let_933, let_977)));
      const int16_t let_1034 = (int16_t)(std::min(let_774, std::min(let_978, let_1028)));
      const int16_t let_1035 = (int16_t)(std::min(let_811, std::min(let_1029, let_775)));
      const int16_t let_1036 = let_670_delayed_32;
      const int16_t let_1037 = let_1036;
      const int16_t let_1038 = (int16_t)(std::min(std::min(let_1037, let_671), std::min(let_575, let_159)));
      const int16_t let_1039 = let_1038;
      const int16_t let_1040 = let_1038;
      const int16_t let_1041 = let_1038;
      const int16_t let_1042 = (int16_t)(std::min(let_1039, let_883));
      const int16_t let_1043 = (int16_t)(std::min(let_751, let_1040));
      const int16_t let_1044 = let_1042;
      const int16_t let_1045 = let_1042;
      const int16_t let_1046 = let_1042;
      const int16_t let_1047 = let_1043;
      const int16_t let_1048 = let_1043;
      const int16_t let_1049 = let_1043;
      const int16_t let_1050 = (int16_t)(std::min(let_1044, std::min(let_945, let_989)));
      const int16_t let_1051 = (int16_t)(std::min(let_931, std::min(let_990, let_1045)));
      const int16_t let_1052 = (int16_t)(std::min(let_976, std::min(let_1046, let_932)));
      const int16_t let_1053 = (int16_t)(std::min(let_1047, std::min(let_948, let_992)));
      const int16_t let_1054 = (int16_t)(std::min(let_786, std::min(let_993, let_1048)));
      const int16_t let_1055 = (int16_t)(std::min(let_823, std::min(let_1049, let_787)));
      const int16_t let_1056 = let_834;
      const int16_t let_1057 = let_834;
      const int16_t let_1058 = let_845;
      const int16_t let_1059 = let_845;
      const int16_t let_1060 = let_845;
      const int16_t let_1061 = let_856;
      const int16_t let_1062 = let_856;
      const int16_t let_1063 = let_856;
      const int16_t let_1064 = let_867;
      const int16_t let_1065 = let_867;
      const int16_t let_1066 = let_867;
      const int16_t let_1067 = let_878;
      const int16_t let_1068 = let_878;
      const int16_t let_1069 = let_878;
      const int16_t let_1070 = let_889;
      const int16_t let_1071 = let_889;
      const int16_t let_1072 = let_889;
      const int16_t let_1073 = let_904;
      const int16_t let_1074 = let_904;
      const int16_t let_1075 = let_904;
      const int16_t let_1076 = let_919;
      const int16_t let_1077 = let_919;
      const int16_t let_1078 = let_919;
      const int16_t let_1079 = let_934;
      const int16_t let_1080 = let_934;
      const int16_t let_1081 = let_934;
      const int16_t let_1082 = let_949;
      const int16_t let_1083 = let_949;
      const int16_t let_1084 = let_949;
      const int16_t let_1085 = let_964;
      const int16_t let_1086 = let_964;
      const int16_t let_1087 = let_964;
      const int16_t let_1088 = let_979;
      const int16_t let_1089 = let_979;
      const int16_t let_1090 = let_979;
      const int16_t let_1091 = let_994;
      const int16_t let_1092 = let_994;
      const int16_t let_1093 = let_994;
      const int16_t let_1094 = let_1010;
      const int16_t let_1095 = let_1010;
      const int16_t let_1096 = let_1010;
      const int16_t let_1097 = let_1030;
      const int16_t let_1098 = let_1030;
      const int16_t let_1099 = let_1030;
      const int16_t let_1100 = let_1050;
      const int16_t let_1101 = let_1050;
      const int16_t let_1102 = let_1050;
      const int16_t let_1103 = let_1011;
      const int16_t let_1104 = let_1011;
      const int16_t let_1105 = let_1011;
      const int16_t let_1106 = let_1031;
      const int16_t let_1107 = let_1031;
      const int16_t let_1108 = let_1031;
      const int16_t let_1109 = let_1051;
      const int16_t let_1110 = let_1051;
      const int16_t let_1111 = let_1051;
      const int16_t let_1112 = let_1012;
      const int16_t let_1113 = let_1012;
      const int16_t let_1114 = let_1012;
      const int16_t let_1115 = let_1032;
      const int16_t let_1116 = let_1032;
      const int16_t let_1117 = let_1032;
      const int16_t let_1118 = let_1052;
      const int16_t let_1119 = let_1052;
      const int16_t let_1120 = let_1052;
      const int16_t let_1121 = let_995;
      const int16_t let_1122 = let_995;
      const int16_t let_1123 = let_995;
      const int16_t let_1124 = let_1013;
      const int16_t let_1125 = let_1013;
      const int16_t let_1126 = let_1013;
      const int16_t let_1127 = let_1033;
      const int16_t let_1128 = let_1033;
      const int16_t let_1129 = let_1033;
      const int16_t let_1130 = let_1053;
      const int16_t let_1131 = let_1053;
      const int16_t let_1132 = let_1053;
      const int16_t let_1133 = let_1014;
      const int16_t let_1134 = let_1014;
      const int16_t let_1135 = let_1014;
      const int16_t let_1136 = let_1034;
      const int16_t let_1137 = let_1034;
      const int16_t let_1138 = let_1034;
      const int16_t let_1139 = let_1054;
      const int16_t let_1140 = let_1054;
      const int16_t let_1141 = let_1054;
      const int16_t let_1142 = let_1015;
      const int16_t let_1143 = let_1015;
      const int16_t let_1144 = let_1015;
      const int16_t let_1145 = let_1035;
      const int16_t let_1146 = let_1035;
      const int16_t let_1147 = let_1035;
      const int16_t let_1148 = let_1055;
      const int16_t let_1149 = let_1055;
      const int16_t let_1150 = let_1055;
      const int16_t let_1151 = let_1056_delayed_1;
      const int16_t let_1152 = let_1151;
      const int16_t let_1153 = let_1151;
      const int16_t let_1154 = let_1058_delayed_1;
      const int16_t let_1155 = let_1154;
      WriteData(fifo_st_0, haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t({(int16_t)(std::min(std::min(let_1061, let_1059), std::min(let_1057, let_749))), (int16_t)(std::min(std::min(let_1064, let_1062), std::min(let_1060, let_757))), (int16_t)(std::min(std::min(let_1067, let_1065), std::min(let_1063, let_769))), (int16_t)(std::min(std::min(let_1070, let_1068), std::min(let_1066, let_781))), (int16_t)(std::min(std::min(let_1073, let_1071), std::min(let_1069, let_793))), (int16_t)(std::min(std::min(let_1076, let_1074), std::min(let_1072, let_805))), (int16_t)(std::min(std::min(let_1079, let_1077), std::min(let_1075, let_817))), (int16_t)(std::min(std::min(let_1082, let_1080), std::min(let_1078, let_829))), (int16_t)(std::min(std::min(let_1085, let_1083), std::min(let_1081, let_840))), (int16_t)(std::min(std::min(let_1088, let_1086), std::min(let_1084, let_851))), (int16_t)(std::min(std::min(let_1091, let_1089), std::min(let_1087, let_862))), (int16_t)(std::min(std::min(let_1094, let_1092), std::min(let_1090, let_873))), (int16_t)(std::min(std::min(let_1097, let_1095), std::min(let_1093, let_884))), (int16_t)(std::min(std::min(let_1100, let_1098), std::min(let_1096, let_895))), (int16_t)(std::min(std::min(let_1103, let_1101), std::min(let_1099, let_910))), (int16_t)(std::min(std::min(let_1106, let_1104), std::min(let_1102, let_925))), (int16_t)(std::min(std::min(let_1109, let_1107), std::min(let_1105, let_940))), (int16_t)(std::min(std::min(let_1112, let_1110), std::min(let_1108, let_955))), (int16_t)(std::min(std::min(let_1115, let_1113), std::min(let_1111, let_970))), (int16_t)(std::min(std::min(let_1118, let_1116), std::min(let_1114, let_985))), (int16_t)(std::min(std::min(let_1121, let_1119), std::min(let_1117, let_1001))), (int16_t)(std::min(std::min(let_1124, let_1122), std::min(let_1120, let_1021))), (int16_t)(std::min(std::min(let_1127, let_1125), std::min(let_1123, let_1041))), (int16_t)(std::min(std::min(let_1130, let_1128), std::min(let_1126, let_679))), (int16_t)(std::min(std::min(let_1133, let_1131), std::min(let_1129, let_687))), (int16_t)(std::min(std::min(let_1136, let_1134), std::min(let_1132, let_695))), (int16_t)(std::min(std::min(let_1139, let_1137), std::min(let_1135, let_703))), (int16_t)(std::min(std::min(let_1142, let_1140), std::min(let_1138, let_711))), (int16_t)(std::min(std::min(let_1145, let_1143), std::min(let_1141, let_719))), (int16_t)(std::min(std::min(let_1148, let_1146), std::min(let_1144, let_727))), (int16_t)(std::min(std::min(let_1152, let_1149), std::min(let_1147, let_735))), (int16_t)(std::min(std::min(let_1155, let_1153), std::min(let_1150, let_743)))}), enabled);
      let_0_delayed_288_buf[ptr_delay_288] = let_0;
      let_2_delayed_288_buf[ptr_delay_288] = let_2;
      let_4_delayed_288_buf[ptr_delay_288] = let_4;
      let_6_delayed_288_buf[ptr_delay_288] = let_6;
      let_8_delayed_288_buf[ptr_delay_288] = let_8;
      let_10_delayed_288_buf[ptr_delay_288] = let_10;
      let_12_delayed_288_buf[ptr_delay_288] = let_12;
      let_14_delayed_288_buf[ptr_delay_288] = let_14;
      let_16_delayed_288_buf[ptr_delay_288] = let_16;
      let_18_delayed_288_buf[ptr_delay_288] = let_18;
      let_20_delayed_288_buf[ptr_delay_288] = let_20;
      let_22_delayed_288_buf[ptr_delay_288] = let_22;
      let_24_delayed_288_buf[ptr_delay_288] = let_24;
      let_26_delayed_288_buf[ptr_delay_288] = let_26;
      let_28_delayed_288_buf[ptr_delay_288] = let_28;
      let_30_delayed_288_buf[ptr_delay_288] = let_30;
      let_32_delayed_288_buf[ptr_delay_288] = let_32;
      let_34_delayed_288_buf[ptr_delay_288] = let_34;
      let_36_delayed_288_buf[ptr_delay_288] = let_36;
      let_38_delayed_288_buf[ptr_delay_288] = let_38;
      let_40_delayed_288_buf[ptr_delay_288] = let_40;
      let_42_delayed_288_buf[ptr_delay_288] = let_42;
      let_44_delayed_288_buf[ptr_delay_288] = let_44;
      let_46_delayed_288_buf[ptr_delay_288] = let_46;
      let_48_delayed_288_buf[ptr_delay_288] = let_48;
      let_50_delayed_288_buf[ptr_delay_288] = let_50;
      let_52_delayed_288_buf[ptr_delay_288] = let_52;
      let_54_delayed_288_buf[ptr_delay_288] = let_54;
      let_56_delayed_288_buf[ptr_delay_288] = let_56;
      let_58_delayed_288_buf[ptr_delay_288] = let_58;
      let_60_delayed_288_buf[ptr_delay_288] = let_60;
      let_62_delayed_288_buf[ptr_delay_288] = let_62;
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
      let_163_delayed_96_buf[ptr_delay_96] = let_163;
      let_168_delayed_96_buf[ptr_delay_96] = let_168;
      let_173_delayed_96_buf[ptr_delay_96] = let_173;
      let_178_delayed_96_buf[ptr_delay_96] = let_178;
      let_183_delayed_96_buf[ptr_delay_96] = let_183;
      let_188_delayed_96_buf[ptr_delay_96] = let_188;
      let_193_delayed_96_buf[ptr_delay_96] = let_193;
      let_198_delayed_96_buf[ptr_delay_96] = let_198;
      let_203_delayed_96_buf[ptr_delay_96] = let_203;
      let_208_delayed_96_buf[ptr_delay_96] = let_208;
      let_213_delayed_96_buf[ptr_delay_96] = let_213;
      let_218_delayed_96_buf[ptr_delay_96] = let_218;
      let_223_delayed_96_buf[ptr_delay_96] = let_223;
      let_228_delayed_96_buf[ptr_delay_96] = let_228;
      let_233_delayed_96_buf[ptr_delay_96] = let_233;
      let_238_delayed_96_buf[ptr_delay_96] = let_238;
      let_243_delayed_96_buf[ptr_delay_96] = let_243;
      let_248_delayed_96_buf[ptr_delay_96] = let_248;
      let_253_delayed_96_buf[ptr_delay_96] = let_253;
      let_258_delayed_96_buf[ptr_delay_96] = let_258;
      let_263_delayed_96_buf[ptr_delay_96] = let_263;
      let_268_delayed_96_buf[ptr_delay_96] = let_268;
      let_273_delayed_96_buf[ptr_delay_96] = let_273;
      let_278_delayed_96_buf[ptr_delay_96] = let_278;
      let_283_delayed_96_buf[ptr_delay_96] = let_283;
      let_288_delayed_96_buf[ptr_delay_96] = let_288;
      let_293_delayed_96_buf[ptr_delay_96] = let_293;
      let_298_delayed_96_buf[ptr_delay_96] = let_298;
      let_303_delayed_96_buf[ptr_delay_96] = let_303;
      let_308_delayed_96_buf[ptr_delay_96] = let_308;
      let_313_delayed_96_buf[ptr_delay_96] = let_313;
      let_318_delayed_96_buf[ptr_delay_96] = let_318;
      let_321_delayed_96_buf[ptr_delay_96] = let_321;
      let_324_delayed_96_buf[ptr_delay_96] = let_324;
      let_327_delayed_96_buf[ptr_delay_96] = let_327;
      let_330_delayed_96_buf[ptr_delay_96] = let_330;
      let_333_delayed_96_buf[ptr_delay_96] = let_333;
      let_336_delayed_96_buf[ptr_delay_96] = let_336;
      let_339_delayed_96_buf[ptr_delay_96] = let_339;
      let_342_delayed_96_buf[ptr_delay_96] = let_342;
      let_345_delayed_96_buf[ptr_delay_96] = let_345;
      let_348_delayed_96_buf[ptr_delay_96] = let_348;
      let_351_delayed_96_buf[ptr_delay_96] = let_351;
      let_354_delayed_96_buf[ptr_delay_96] = let_354;
      let_357_delayed_96_buf[ptr_delay_96] = let_357;
      let_360_delayed_96_buf[ptr_delay_96] = let_360;
      let_363_delayed_96_buf[ptr_delay_96] = let_363;
      let_366_delayed_96_buf[ptr_delay_96] = let_366;
      let_369_delayed_96_buf[ptr_delay_96] = let_369;
      let_372_delayed_96_buf[ptr_delay_96] = let_372;
      let_375_delayed_96_buf[ptr_delay_96] = let_375;
      let_378_delayed_96_buf[ptr_delay_96] = let_378;
      let_381_delayed_96_buf[ptr_delay_96] = let_381;
      let_384_delayed_96_buf[ptr_delay_96] = let_384;
      let_387_delayed_96_buf[ptr_delay_96] = let_387;
      let_390_delayed_96_buf[ptr_delay_96] = let_390;
      let_393_delayed_96_buf[ptr_delay_96] = let_393;
      let_396_delayed_96_buf[ptr_delay_96] = let_396;
      let_399_delayed_96_buf[ptr_delay_96] = let_399;
      let_402_delayed_96_buf[ptr_delay_96] = let_402;
      let_405_delayed_96_buf[ptr_delay_96] = let_405;
      let_408_delayed_96_buf[ptr_delay_96] = let_408;
      let_411_delayed_96_buf[ptr_delay_96] = let_411;
      let_414_delayed_96_buf[ptr_delay_96] = let_414;
      let_419_delayed_32_buf[ptr_delay_32] = let_419;
      let_424_delayed_32_buf[ptr_delay_32] = let_424;
      let_429_delayed_32_buf[ptr_delay_32] = let_429;
      let_434_delayed_32_buf[ptr_delay_32] = let_434;
      let_439_delayed_32_buf[ptr_delay_32] = let_439;
      let_444_delayed_32_buf[ptr_delay_32] = let_444;
      let_449_delayed_32_buf[ptr_delay_32] = let_449;
      let_454_delayed_32_buf[ptr_delay_32] = let_454;
      let_459_delayed_32_buf[ptr_delay_32] = let_459;
      let_464_delayed_32_buf[ptr_delay_32] = let_464;
      let_469_delayed_32_buf[ptr_delay_32] = let_469;
      let_474_delayed_32_buf[ptr_delay_32] = let_474;
      let_479_delayed_32_buf[ptr_delay_32] = let_479;
      let_484_delayed_32_buf[ptr_delay_32] = let_484;
      let_489_delayed_32_buf[ptr_delay_32] = let_489;
      let_494_delayed_32_buf[ptr_delay_32] = let_494;
      let_499_delayed_32_buf[ptr_delay_32] = let_499;
      let_504_delayed_32_buf[ptr_delay_32] = let_504;
      let_509_delayed_32_buf[ptr_delay_32] = let_509;
      let_514_delayed_32_buf[ptr_delay_32] = let_514;
      let_519_delayed_32_buf[ptr_delay_32] = let_519;
      let_524_delayed_32_buf[ptr_delay_32] = let_524;
      let_529_delayed_32_buf[ptr_delay_32] = let_529;
      let_534_delayed_32_buf[ptr_delay_32] = let_534;
      let_539_delayed_32_buf[ptr_delay_32] = let_539;
      let_544_delayed_32_buf[ptr_delay_32] = let_544;
      let_549_delayed_32_buf[ptr_delay_32] = let_549;
      let_554_delayed_32_buf[ptr_delay_32] = let_554;
      let_559_delayed_32_buf[ptr_delay_32] = let_559;
      let_564_delayed_32_buf[ptr_delay_32] = let_564;
      let_569_delayed_32_buf[ptr_delay_32] = let_569;
      let_574_delayed_32_buf[ptr_delay_32] = let_574;
      let_577_delayed_32_buf[ptr_delay_32] = let_577;
      let_675_delayed_1_buf[ptr_delay_1] = let_675;
      let_580_delayed_32_buf[ptr_delay_32] = let_580;
      let_683_delayed_1_buf[ptr_delay_1] = let_683;
      let_583_delayed_32_buf[ptr_delay_32] = let_583;
      let_691_delayed_1_buf[ptr_delay_1] = let_691;
      let_586_delayed_32_buf[ptr_delay_32] = let_586;
      let_699_delayed_1_buf[ptr_delay_1] = let_699;
      let_589_delayed_32_buf[ptr_delay_32] = let_589;
      let_707_delayed_1_buf[ptr_delay_1] = let_707;
      let_592_delayed_32_buf[ptr_delay_32] = let_592;
      let_715_delayed_1_buf[ptr_delay_1] = let_715;
      let_595_delayed_32_buf[ptr_delay_32] = let_595;
      let_723_delayed_1_buf[ptr_delay_1] = let_723;
      let_598_delayed_32_buf[ptr_delay_32] = let_598;
      let_731_delayed_1_buf[ptr_delay_1] = let_731;
      let_601_delayed_32_buf[ptr_delay_32] = let_601;
      let_739_delayed_1_buf[ptr_delay_1] = let_739;
      let_604_delayed_32_buf[ptr_delay_32] = let_604;
      let_747_delayed_1_buf[ptr_delay_1] = let_747;
      let_607_delayed_32_buf[ptr_delay_32] = let_607;
      let_759_delayed_1_buf[ptr_delay_1] = let_759;
      let_610_delayed_32_buf[ptr_delay_32] = let_610;
      let_771_delayed_1_buf[ptr_delay_1] = let_771;
      let_613_delayed_32_buf[ptr_delay_32] = let_613;
      let_783_delayed_1_buf[ptr_delay_1] = let_783;
      let_616_delayed_32_buf[ptr_delay_32] = let_616;
      let_795_delayed_1_buf[ptr_delay_1] = let_795;
      let_619_delayed_32_buf[ptr_delay_32] = let_619;
      let_807_delayed_1_buf[ptr_delay_1] = let_807;
      let_622_delayed_32_buf[ptr_delay_32] = let_622;
      let_819_delayed_1_buf[ptr_delay_1] = let_819;
      let_625_delayed_32_buf[ptr_delay_32] = let_625;
      let_628_delayed_32_buf[ptr_delay_32] = let_628;
      let_631_delayed_32_buf[ptr_delay_32] = let_631;
      let_634_delayed_32_buf[ptr_delay_32] = let_634;
      let_637_delayed_32_buf[ptr_delay_32] = let_637;
      let_640_delayed_32_buf[ptr_delay_32] = let_640;
      let_643_delayed_32_buf[ptr_delay_32] = let_643;
      let_646_delayed_32_buf[ptr_delay_32] = let_646;
      let_649_delayed_32_buf[ptr_delay_32] = let_649;
      let_652_delayed_32_buf[ptr_delay_32] = let_652;
      let_655_delayed_32_buf[ptr_delay_32] = let_655;
      let_658_delayed_32_buf[ptr_delay_32] = let_658;
      let_661_delayed_32_buf[ptr_delay_32] = let_661;
      let_664_delayed_32_buf[ptr_delay_32] = let_664;
      let_667_delayed_32_buf[ptr_delay_32] = let_667;
      let_670_delayed_32_buf[ptr_delay_32] = let_670;
      let_1056_delayed_1_buf[ptr_delay_1] = let_1056;
      let_1058_delayed_1_buf[ptr_delay_1] = let_1058;
      ptr_delay_288 < 287 ? (++ptr_delay_288) : (ptr_delay_288 = 0);
      ptr_delay_32 < 31 ? (++ptr_delay_32) : (ptr_delay_32 = 0);
      ptr_delay_96 < 95 ? (++ptr_delay_96) : (ptr_delay_96 = 0);
      ptr_delay_1 < 0 ? (++ptr_delay_1) : (ptr_delay_1 = 0);
    } // if not empty
  } // for module_1
} // Module1Func

void Module2Func(
  /*output*/ hls::stream<Data<ap_uint<512>>>& dram_output_bank_1_fifo, 
  /* input*/ hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = dram_output_bank_1_fifo
#pragma HLS aggregate bit variable = fifo_ld_0
#ifdef __VITIS_HLS__
#endif  // __VITIS_HLS__
module_2:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
    if (!fifo_ld_0.empty())
    {
      haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t fifo_ref_0;
      ap_uint<512> dram_output_bank_1_buf;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      dram_output_bank_1_buf(511, 496) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_0);
      dram_output_bank_1_buf(495, 480) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_1);
      dram_output_bank_1_buf(479, 464) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_2);
      dram_output_bank_1_buf(463, 448) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_3);
      dram_output_bank_1_buf(447, 432) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_4);
      dram_output_bank_1_buf(431, 416) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_5);
      dram_output_bank_1_buf(415, 400) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_6);
      dram_output_bank_1_buf(399, 384) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_7);
      dram_output_bank_1_buf(383, 368) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_8);
      dram_output_bank_1_buf(367, 352) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_9);
      dram_output_bank_1_buf(351, 336) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_10);
      dram_output_bank_1_buf(335, 320) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_11);
      dram_output_bank_1_buf(319, 304) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_12);
      dram_output_bank_1_buf(303, 288) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_13);
      dram_output_bank_1_buf(287, 272) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_14);
      dram_output_bank_1_buf(271, 256) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_15);
      dram_output_bank_1_buf(255, 240) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_16);
      dram_output_bank_1_buf(239, 224) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_17);
      dram_output_bank_1_buf(223, 208) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_18);
      dram_output_bank_1_buf(207, 192) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_19);
      dram_output_bank_1_buf(191, 176) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_20);
      dram_output_bank_1_buf(175, 160) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_21);
      dram_output_bank_1_buf(159, 144) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_22);
      dram_output_bank_1_buf(143, 128) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_23);
      dram_output_bank_1_buf(127, 112) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_24);
      dram_output_bank_1_buf(111, 96) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_25);
      dram_output_bank_1_buf(95, 80) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_26);
      dram_output_bank_1_buf(79, 64) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_27);
      dram_output_bank_1_buf(63, 48) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_28);
      dram_output_bank_1_buf(47, 32) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_29);
      dram_output_bank_1_buf(31, 16) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_30);
      dram_output_bank_1_buf(15, 0) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_31);
      WriteData(dram_output_bank_1_fifo, dram_output_bank_1_buf, enabled);
    } // if not empty
  } // for module_2
} // Module2Func

extern "C" {

void erosion_kernel(
  ap_uint<512>* bank_1_output, 
  ap_uint<512>* bank_0_input, 
  uint64_t coalesced_data_num)
{
#pragma HLS interface m_axi port = bank_1_output offset = slave bundle = output_bank_1 depth = 33346
#pragma HLS interface m_axi port = bank_0_input offset = slave bundle = input_bank_0 depth = 33346
#pragma HLS interface s_axilite port = bank_1_output bundle = control
#pragma HLS interface s_axilite port = bank_0_input bundle = control
#pragma HLS interface s_axilite port = coalesced_data_num bundle = control
#pragma HLS interface s_axilite port = return bundle = control

  hls::stream<Data<ap_uint<512>>> bank_0_input_buf("bank_0_input_buf");
#pragma HLS stream variable = bank_0_input_buf depth = 32
#pragma HLS aggregate bit variable = bank_0_input_buf
  hls::stream<Data<ap_uint<512>>> bank_1_output_buf("bank_1_output_buf");
#pragma HLS stream variable = bank_1_output_buf depth = 32
#pragma HLS aggregate bit variable = bank_1_output_buf

  hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>> from_input_bank_0_to_module_0("from_input_bank_0_to_module_0");
#pragma HLS stream variable = from_input_bank_0_to_module_0 depth = 3
#pragma HLS aggregate bit variable = from_input_bank_0_to_module_0
  hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>> from_module_0_to_output_bank_1("from_module_0_to_output_bank_1");
#pragma HLS stream variable = from_module_0_to_output_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_module_0_to_output_bank_1

#pragma HLS dataflow
  BurstRead(bank_0_input_buf, bank_0_input, coalesced_data_num);
  Module0Func(
      /*output*/ from_input_bank_0_to_module_0, 
      /* input*/ bank_0_input_buf);
  Module1Func(
      /*output*/ from_module_0_to_output_bank_1, 
      /* input*/ from_input_bank_0_to_module_0);
  Module2Func(
      /*output*/ bank_1_output_buf, 
      /* input*/ from_module_0_to_output_bank_1);
  BurstWrite(bank_1_output, bank_1_output_buf, coalesced_data_num);
}

}  // extern "C"
