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
  /* input*/ hls::stream<Data<ap_uint<512>>>& dram_img_bank_0_fifo)
{
#pragma HLS aggregate bit variable = dram_img_bank_0_fifo
#pragma HLS aggregate bit variable = fifo_st_0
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
      WriteData(fifo_st_0, {Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(479, 464))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(511, 496))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(463, 448))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(495, 480))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(447, 432))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(431, 416))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(415, 400))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(399, 384))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(383, 368))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(367, 352))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(351, 336))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(335, 320))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(319, 304))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(303, 288))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(287, 272))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(271, 256))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(255, 240))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(239, 224))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(223, 208))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(207, 192))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(191, 176))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(175, 160))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(159, 144))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(143, 128))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(127, 112))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(111, 96))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(95, 80))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(79, 64))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(63, 48))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(47, 32))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(31, 16))), Reinterpret<int16_t>(static_cast<ap_uint<16>>(dram_img_bank_0_buf(15, 0)))}, enabled);
    } // if not empty
  } // for module_0
} // Module0Func

void Module1Func(
  /*output*/ hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>>& fifo_st_0, 
  /* input*/ hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = fifo_st_0
#pragma HLS aggregate bit variable = fifo_ld_0
  ap_uint<5> ptr_delay_32 = 0;
  ap_uint<1> ptr_delay_1 = 0;
  ap_uint<5> ptr_delay_31 = 0;
  int16_t let_0_delayed_32_buf[32];
  int16_t let_6_delayed_1_buf[1];
  int16_t let_9_delayed_32_buf[32];
  int16_t let_15_delayed_1_buf[1];
  int16_t let_19_delayed_32_buf[32];
  int16_t let_25_delayed_32_buf[32];
  int16_t let_31_delayed_32_buf[32];
  int16_t let_37_delayed_32_buf[32];
  int16_t let_43_delayed_32_buf[32];
  int16_t let_49_delayed_32_buf[32];
  int16_t let_55_delayed_32_buf[32];
  int16_t let_61_delayed_32_buf[32];
  int16_t let_67_delayed_32_buf[32];
  int16_t let_73_delayed_32_buf[32];
  int16_t let_79_delayed_32_buf[32];
  int16_t let_85_delayed_32_buf[32];
  int16_t let_91_delayed_32_buf[32];
  int16_t let_97_delayed_32_buf[32];
  int16_t let_103_delayed_32_buf[32];
  int16_t let_109_delayed_32_buf[32];
  int16_t let_115_delayed_32_buf[32];
  int16_t let_121_delayed_32_buf[32];
  int16_t let_127_delayed_32_buf[32];
  int16_t let_133_delayed_32_buf[32];
  int16_t let_139_delayed_32_buf[32];
  int16_t let_145_delayed_32_buf[32];
  int16_t let_151_delayed_32_buf[32];
  int16_t let_157_delayed_32_buf[32];
  int16_t let_163_delayed_32_buf[32];
  int16_t let_169_delayed_32_buf[32];
  int16_t let_175_delayed_32_buf[32];
  int16_t let_181_delayed_32_buf[32];
  int16_t let_188_delayed_32_buf[32];
  int16_t let_192_delayed_31_buf[31];
  int16_t let_197_delayed_32_buf[32];
  int16_t let_201_delayed_31_buf[31];
  int16_t let_205_delayed_32_buf[32];
  int16_t let_209_delayed_32_buf[32];
  int16_t let_213_delayed_32_buf[32];
  int16_t let_217_delayed_32_buf[32];
  int16_t let_221_delayed_32_buf[32];
  int16_t let_225_delayed_32_buf[32];
  int16_t let_229_delayed_32_buf[32];
  int16_t let_233_delayed_32_buf[32];
  int16_t let_237_delayed_32_buf[32];
  int16_t let_241_delayed_32_buf[32];
  int16_t let_245_delayed_32_buf[32];
  int16_t let_249_delayed_32_buf[32];
  int16_t let_253_delayed_32_buf[32];
  int16_t let_257_delayed_32_buf[32];
  int16_t let_261_delayed_32_buf[32];
  int16_t let_265_delayed_32_buf[32];
  int16_t let_269_delayed_32_buf[32];
  int16_t let_273_delayed_32_buf[32];
  int16_t let_277_delayed_32_buf[32];
  int16_t let_281_delayed_32_buf[32];
  int16_t let_285_delayed_32_buf[32];
  int16_t let_289_delayed_32_buf[32];
  int16_t let_293_delayed_32_buf[32];
  int16_t let_297_delayed_32_buf[32];
  int16_t let_301_delayed_32_buf[32];
  int16_t let_305_delayed_32_buf[32];
  int16_t let_309_delayed_32_buf[32];
  int16_t let_313_delayed_32_buf[32];
  int16_t let_323_delayed_1_buf[1];
  int16_t let_332_delayed_1_buf[1];
  int16_t let_615_delayed_31_buf[31];
  int16_t let_618_delayed_31_buf[31];
  int16_t let_621_delayed_1_buf[1];
  int16_t let_627_delayed_1_buf[1];
#ifdef __VITIS_HLS__
#pragma HLS bind_storage variable = let_0_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_6_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_9_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_15_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_19_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_25_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_31_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_37_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_43_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_49_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_55_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_61_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_67_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_73_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_79_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_85_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_91_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_97_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_103_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_109_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_115_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_121_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_127_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_133_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_139_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_145_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_151_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_157_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_163_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_169_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_175_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_181_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_188_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_192_delayed_31_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_197_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_201_delayed_31_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_205_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_209_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_213_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_217_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_221_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_225_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_229_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_233_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_237_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_241_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_245_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_249_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_253_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_257_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_261_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_265_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_269_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_273_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_277_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_281_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_285_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_289_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_293_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_297_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_301_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_305_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_309_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_313_delayed_32_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_323_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_332_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_615_delayed_31_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_618_delayed_31_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_621_delayed_1_buf type = ram_s2p latency = 3
#pragma HLS bind_storage variable = let_627_delayed_1_buf type = ram_s2p latency = 3
#endif  // __VITIS_HLS__
module_1:
  for (bool enable = true; enable;)
  {
#pragma HLS pipeline II = 1
#pragma HLS dependence inter true variable = let_0_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_6_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_9_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_15_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_19_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_25_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_31_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_37_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_43_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_49_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_55_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_61_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_67_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_73_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_79_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_85_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_91_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_97_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_103_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_109_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_115_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_121_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_127_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_133_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_139_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_145_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_151_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_157_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_163_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_169_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_175_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_181_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_188_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_192_delayed_31_buf distance = 31
#pragma HLS dependence inter true variable = let_197_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_201_delayed_31_buf distance = 31
#pragma HLS dependence inter true variable = let_205_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_209_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_213_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_217_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_221_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_225_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_229_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_233_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_237_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_241_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_245_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_249_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_253_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_257_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_261_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_265_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_269_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_273_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_277_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_281_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_285_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_289_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_293_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_297_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_301_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_305_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_309_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_313_delayed_32_buf distance = 32
#pragma HLS dependence inter true variable = let_323_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_332_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_615_delayed_31_buf distance = 31
#pragma HLS dependence inter true variable = let_618_delayed_31_buf distance = 31
#pragma HLS dependence inter true variable = let_621_delayed_1_buf distance = 1
#pragma HLS dependence inter true variable = let_627_delayed_1_buf distance = 1
    if (!fifo_ld_0.empty())
    {
      haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t fifo_ref_0;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      const int16_t let_0_delayed_32 = let_0_delayed_32_buf[ptr_delay_32];;
      const int16_t let_6_delayed_1 = let_6_delayed_1_buf[ptr_delay_1];;
      const int16_t let_9_delayed_32 = let_9_delayed_32_buf[ptr_delay_32];;
      const int16_t let_15_delayed_1 = let_15_delayed_1_buf[ptr_delay_1];;
      const int16_t let_19_delayed_32 = let_19_delayed_32_buf[ptr_delay_32];;
      const int16_t let_25_delayed_32 = let_25_delayed_32_buf[ptr_delay_32];;
      const int16_t let_31_delayed_32 = let_31_delayed_32_buf[ptr_delay_32];;
      const int16_t let_37_delayed_32 = let_37_delayed_32_buf[ptr_delay_32];;
      const int16_t let_43_delayed_32 = let_43_delayed_32_buf[ptr_delay_32];;
      const int16_t let_49_delayed_32 = let_49_delayed_32_buf[ptr_delay_32];;
      const int16_t let_55_delayed_32 = let_55_delayed_32_buf[ptr_delay_32];;
      const int16_t let_61_delayed_32 = let_61_delayed_32_buf[ptr_delay_32];;
      const int16_t let_67_delayed_32 = let_67_delayed_32_buf[ptr_delay_32];;
      const int16_t let_73_delayed_32 = let_73_delayed_32_buf[ptr_delay_32];;
      const int16_t let_79_delayed_32 = let_79_delayed_32_buf[ptr_delay_32];;
      const int16_t let_85_delayed_32 = let_85_delayed_32_buf[ptr_delay_32];;
      const int16_t let_91_delayed_32 = let_91_delayed_32_buf[ptr_delay_32];;
      const int16_t let_97_delayed_32 = let_97_delayed_32_buf[ptr_delay_32];;
      const int16_t let_103_delayed_32 = let_103_delayed_32_buf[ptr_delay_32];;
      const int16_t let_109_delayed_32 = let_109_delayed_32_buf[ptr_delay_32];;
      const int16_t let_115_delayed_32 = let_115_delayed_32_buf[ptr_delay_32];;
      const int16_t let_121_delayed_32 = let_121_delayed_32_buf[ptr_delay_32];;
      const int16_t let_127_delayed_32 = let_127_delayed_32_buf[ptr_delay_32];;
      const int16_t let_133_delayed_32 = let_133_delayed_32_buf[ptr_delay_32];;
      const int16_t let_139_delayed_32 = let_139_delayed_32_buf[ptr_delay_32];;
      const int16_t let_145_delayed_32 = let_145_delayed_32_buf[ptr_delay_32];;
      const int16_t let_151_delayed_32 = let_151_delayed_32_buf[ptr_delay_32];;
      const int16_t let_157_delayed_32 = let_157_delayed_32_buf[ptr_delay_32];;
      const int16_t let_163_delayed_32 = let_163_delayed_32_buf[ptr_delay_32];;
      const int16_t let_169_delayed_32 = let_169_delayed_32_buf[ptr_delay_32];;
      const int16_t let_175_delayed_32 = let_175_delayed_32_buf[ptr_delay_32];;
      const int16_t let_181_delayed_32 = let_181_delayed_32_buf[ptr_delay_32];;
      const int16_t let_188_delayed_32 = let_188_delayed_32_buf[ptr_delay_32];;
      const int16_t let_192_delayed_31 = let_192_delayed_31_buf[ptr_delay_31];;
      const int16_t let_197_delayed_32 = let_197_delayed_32_buf[ptr_delay_32];;
      const int16_t let_201_delayed_31 = let_201_delayed_31_buf[ptr_delay_31];;
      const int16_t let_205_delayed_32 = let_205_delayed_32_buf[ptr_delay_32];;
      const int16_t let_209_delayed_32 = let_209_delayed_32_buf[ptr_delay_32];;
      const int16_t let_213_delayed_32 = let_213_delayed_32_buf[ptr_delay_32];;
      const int16_t let_217_delayed_32 = let_217_delayed_32_buf[ptr_delay_32];;
      const int16_t let_221_delayed_32 = let_221_delayed_32_buf[ptr_delay_32];;
      const int16_t let_225_delayed_32 = let_225_delayed_32_buf[ptr_delay_32];;
      const int16_t let_229_delayed_32 = let_229_delayed_32_buf[ptr_delay_32];;
      const int16_t let_233_delayed_32 = let_233_delayed_32_buf[ptr_delay_32];;
      const int16_t let_237_delayed_32 = let_237_delayed_32_buf[ptr_delay_32];;
      const int16_t let_241_delayed_32 = let_241_delayed_32_buf[ptr_delay_32];;
      const int16_t let_245_delayed_32 = let_245_delayed_32_buf[ptr_delay_32];;
      const int16_t let_249_delayed_32 = let_249_delayed_32_buf[ptr_delay_32];;
      const int16_t let_253_delayed_32 = let_253_delayed_32_buf[ptr_delay_32];;
      const int16_t let_257_delayed_32 = let_257_delayed_32_buf[ptr_delay_32];;
      const int16_t let_261_delayed_32 = let_261_delayed_32_buf[ptr_delay_32];;
      const int16_t let_265_delayed_32 = let_265_delayed_32_buf[ptr_delay_32];;
      const int16_t let_269_delayed_32 = let_269_delayed_32_buf[ptr_delay_32];;
      const int16_t let_273_delayed_32 = let_273_delayed_32_buf[ptr_delay_32];;
      const int16_t let_277_delayed_32 = let_277_delayed_32_buf[ptr_delay_32];;
      const int16_t let_281_delayed_32 = let_281_delayed_32_buf[ptr_delay_32];;
      const int16_t let_285_delayed_32 = let_285_delayed_32_buf[ptr_delay_32];;
      const int16_t let_289_delayed_32 = let_289_delayed_32_buf[ptr_delay_32];;
      const int16_t let_293_delayed_32 = let_293_delayed_32_buf[ptr_delay_32];;
      const int16_t let_297_delayed_32 = let_297_delayed_32_buf[ptr_delay_32];;
      const int16_t let_301_delayed_32 = let_301_delayed_32_buf[ptr_delay_32];;
      const int16_t let_305_delayed_32 = let_305_delayed_32_buf[ptr_delay_32];;
      const int16_t let_309_delayed_32 = let_309_delayed_32_buf[ptr_delay_32];;
      const int16_t let_313_delayed_32 = let_313_delayed_32_buf[ptr_delay_32];;
      const int16_t let_323_delayed_1 = let_323_delayed_1_buf[ptr_delay_1];;
      const int16_t let_332_delayed_1 = let_332_delayed_1_buf[ptr_delay_1];;
      const int16_t let_615_delayed_31 = let_615_delayed_31_buf[ptr_delay_31];;
      const int16_t let_618_delayed_31 = let_618_delayed_31_buf[ptr_delay_31];;
      const int16_t let_621_delayed_1 = let_621_delayed_1_buf[ptr_delay_1];;
      const int16_t let_627_delayed_1 = let_627_delayed_1_buf[ptr_delay_1];;
      const int16_t let_0 = fifo_ref_0.val_0;
      const int16_t let_1 = fifo_ref_0.val_0;
      const int16_t let_2 = fifo_ref_0.val_0;
      const int16_t let_3 = fifo_ref_0.val_0;
      const int16_t let_4 = fifo_ref_0.val_0;
      const int16_t let_5 = fifo_ref_0.val_0;
      const int16_t let_6 = fifo_ref_0.val_1;
      const int16_t let_7 = fifo_ref_0.val_1;
      const int16_t let_8 = fifo_ref_0.val_1;
      const int16_t let_9 = fifo_ref_0.val_2;
      const int16_t let_10 = fifo_ref_0.val_2;
      const int16_t let_11 = fifo_ref_0.val_2;
      const int16_t let_12 = fifo_ref_0.val_2;
      const int16_t let_13 = fifo_ref_0.val_2;
      const int16_t let_14 = fifo_ref_0.val_2;
      const int16_t let_15 = fifo_ref_0.val_3;
      const int16_t let_16 = fifo_ref_0.val_3;
      const int16_t let_17 = fifo_ref_0.val_3;
      const int16_t let_18 = fifo_ref_0.val_3;
      const int16_t let_19 = fifo_ref_0.val_4;
      const int16_t let_20 = fifo_ref_0.val_4;
      const int16_t let_21 = fifo_ref_0.val_4;
      const int16_t let_22 = fifo_ref_0.val_4;
      const int16_t let_23 = fifo_ref_0.val_4;
      const int16_t let_24 = fifo_ref_0.val_4;
      const int16_t let_25 = fifo_ref_0.val_5;
      const int16_t let_26 = fifo_ref_0.val_5;
      const int16_t let_27 = fifo_ref_0.val_5;
      const int16_t let_28 = fifo_ref_0.val_5;
      const int16_t let_29 = fifo_ref_0.val_5;
      const int16_t let_30 = fifo_ref_0.val_5;
      const int16_t let_31 = fifo_ref_0.val_6;
      const int16_t let_32 = fifo_ref_0.val_6;
      const int16_t let_33 = fifo_ref_0.val_6;
      const int16_t let_34 = fifo_ref_0.val_6;
      const int16_t let_35 = fifo_ref_0.val_6;
      const int16_t let_36 = fifo_ref_0.val_6;
      const int16_t let_37 = fifo_ref_0.val_7;
      const int16_t let_38 = fifo_ref_0.val_7;
      const int16_t let_39 = fifo_ref_0.val_7;
      const int16_t let_40 = fifo_ref_0.val_7;
      const int16_t let_41 = fifo_ref_0.val_7;
      const int16_t let_42 = fifo_ref_0.val_7;
      const int16_t let_43 = fifo_ref_0.val_8;
      const int16_t let_44 = fifo_ref_0.val_8;
      const int16_t let_45 = fifo_ref_0.val_8;
      const int16_t let_46 = fifo_ref_0.val_8;
      const int16_t let_47 = fifo_ref_0.val_8;
      const int16_t let_48 = fifo_ref_0.val_8;
      const int16_t let_49 = fifo_ref_0.val_9;
      const int16_t let_50 = fifo_ref_0.val_9;
      const int16_t let_51 = fifo_ref_0.val_9;
      const int16_t let_52 = fifo_ref_0.val_9;
      const int16_t let_53 = fifo_ref_0.val_9;
      const int16_t let_54 = fifo_ref_0.val_9;
      const int16_t let_55 = fifo_ref_0.val_10;
      const int16_t let_56 = fifo_ref_0.val_10;
      const int16_t let_57 = fifo_ref_0.val_10;
      const int16_t let_58 = fifo_ref_0.val_10;
      const int16_t let_59 = fifo_ref_0.val_10;
      const int16_t let_60 = fifo_ref_0.val_10;
      const int16_t let_61 = fifo_ref_0.val_11;
      const int16_t let_62 = fifo_ref_0.val_11;
      const int16_t let_63 = fifo_ref_0.val_11;
      const int16_t let_64 = fifo_ref_0.val_11;
      const int16_t let_65 = fifo_ref_0.val_11;
      const int16_t let_66 = fifo_ref_0.val_11;
      const int16_t let_67 = fifo_ref_0.val_12;
      const int16_t let_68 = fifo_ref_0.val_12;
      const int16_t let_69 = fifo_ref_0.val_12;
      const int16_t let_70 = fifo_ref_0.val_12;
      const int16_t let_71 = fifo_ref_0.val_12;
      const int16_t let_72 = fifo_ref_0.val_12;
      const int16_t let_73 = fifo_ref_0.val_13;
      const int16_t let_74 = fifo_ref_0.val_13;
      const int16_t let_75 = fifo_ref_0.val_13;
      const int16_t let_76 = fifo_ref_0.val_13;
      const int16_t let_77 = fifo_ref_0.val_13;
      const int16_t let_78 = fifo_ref_0.val_13;
      const int16_t let_79 = fifo_ref_0.val_14;
      const int16_t let_80 = fifo_ref_0.val_14;
      const int16_t let_81 = fifo_ref_0.val_14;
      const int16_t let_82 = fifo_ref_0.val_14;
      const int16_t let_83 = fifo_ref_0.val_14;
      const int16_t let_84 = fifo_ref_0.val_14;
      const int16_t let_85 = fifo_ref_0.val_15;
      const int16_t let_86 = fifo_ref_0.val_15;
      const int16_t let_87 = fifo_ref_0.val_15;
      const int16_t let_88 = fifo_ref_0.val_15;
      const int16_t let_89 = fifo_ref_0.val_15;
      const int16_t let_90 = fifo_ref_0.val_15;
      const int16_t let_91 = fifo_ref_0.val_16;
      const int16_t let_92 = fifo_ref_0.val_16;
      const int16_t let_93 = fifo_ref_0.val_16;
      const int16_t let_94 = fifo_ref_0.val_16;
      const int16_t let_95 = fifo_ref_0.val_16;
      const int16_t let_96 = fifo_ref_0.val_16;
      const int16_t let_97 = fifo_ref_0.val_17;
      const int16_t let_98 = fifo_ref_0.val_17;
      const int16_t let_99 = fifo_ref_0.val_17;
      const int16_t let_100 = fifo_ref_0.val_17;
      const int16_t let_101 = fifo_ref_0.val_17;
      const int16_t let_102 = fifo_ref_0.val_17;
      const int16_t let_103 = fifo_ref_0.val_18;
      const int16_t let_104 = fifo_ref_0.val_18;
      const int16_t let_105 = fifo_ref_0.val_18;
      const int16_t let_106 = fifo_ref_0.val_18;
      const int16_t let_107 = fifo_ref_0.val_18;
      const int16_t let_108 = fifo_ref_0.val_18;
      const int16_t let_109 = fifo_ref_0.val_19;
      const int16_t let_110 = fifo_ref_0.val_19;
      const int16_t let_111 = fifo_ref_0.val_19;
      const int16_t let_112 = fifo_ref_0.val_19;
      const int16_t let_113 = fifo_ref_0.val_19;
      const int16_t let_114 = fifo_ref_0.val_19;
      const int16_t let_115 = fifo_ref_0.val_20;
      const int16_t let_116 = fifo_ref_0.val_20;
      const int16_t let_117 = fifo_ref_0.val_20;
      const int16_t let_118 = fifo_ref_0.val_20;
      const int16_t let_119 = fifo_ref_0.val_20;
      const int16_t let_120 = fifo_ref_0.val_20;
      const int16_t let_121 = fifo_ref_0.val_21;
      const int16_t let_122 = fifo_ref_0.val_21;
      const int16_t let_123 = fifo_ref_0.val_21;
      const int16_t let_124 = fifo_ref_0.val_21;
      const int16_t let_125 = fifo_ref_0.val_21;
      const int16_t let_126 = fifo_ref_0.val_21;
      const int16_t let_127 = fifo_ref_0.val_22;
      const int16_t let_128 = fifo_ref_0.val_22;
      const int16_t let_129 = fifo_ref_0.val_22;
      const int16_t let_130 = fifo_ref_0.val_22;
      const int16_t let_131 = fifo_ref_0.val_22;
      const int16_t let_132 = fifo_ref_0.val_22;
      const int16_t let_133 = fifo_ref_0.val_23;
      const int16_t let_134 = fifo_ref_0.val_23;
      const int16_t let_135 = fifo_ref_0.val_23;
      const int16_t let_136 = fifo_ref_0.val_23;
      const int16_t let_137 = fifo_ref_0.val_23;
      const int16_t let_138 = fifo_ref_0.val_23;
      const int16_t let_139 = fifo_ref_0.val_24;
      const int16_t let_140 = fifo_ref_0.val_24;
      const int16_t let_141 = fifo_ref_0.val_24;
      const int16_t let_142 = fifo_ref_0.val_24;
      const int16_t let_143 = fifo_ref_0.val_24;
      const int16_t let_144 = fifo_ref_0.val_24;
      const int16_t let_145 = fifo_ref_0.val_25;
      const int16_t let_146 = fifo_ref_0.val_25;
      const int16_t let_147 = fifo_ref_0.val_25;
      const int16_t let_148 = fifo_ref_0.val_25;
      const int16_t let_149 = fifo_ref_0.val_25;
      const int16_t let_150 = fifo_ref_0.val_25;
      const int16_t let_151 = fifo_ref_0.val_26;
      const int16_t let_152 = fifo_ref_0.val_26;
      const int16_t let_153 = fifo_ref_0.val_26;
      const int16_t let_154 = fifo_ref_0.val_26;
      const int16_t let_155 = fifo_ref_0.val_26;
      const int16_t let_156 = fifo_ref_0.val_26;
      const int16_t let_157 = fifo_ref_0.val_27;
      const int16_t let_158 = fifo_ref_0.val_27;
      const int16_t let_159 = fifo_ref_0.val_27;
      const int16_t let_160 = fifo_ref_0.val_27;
      const int16_t let_161 = fifo_ref_0.val_27;
      const int16_t let_162 = fifo_ref_0.val_27;
      const int16_t let_163 = fifo_ref_0.val_28;
      const int16_t let_164 = fifo_ref_0.val_28;
      const int16_t let_165 = fifo_ref_0.val_28;
      const int16_t let_166 = fifo_ref_0.val_28;
      const int16_t let_167 = fifo_ref_0.val_28;
      const int16_t let_168 = fifo_ref_0.val_28;
      const int16_t let_169 = fifo_ref_0.val_29;
      const int16_t let_170 = fifo_ref_0.val_29;
      const int16_t let_171 = fifo_ref_0.val_29;
      const int16_t let_172 = fifo_ref_0.val_29;
      const int16_t let_173 = fifo_ref_0.val_29;
      const int16_t let_174 = fifo_ref_0.val_29;
      const int16_t let_175 = fifo_ref_0.val_30;
      const int16_t let_176 = fifo_ref_0.val_30;
      const int16_t let_177 = fifo_ref_0.val_30;
      const int16_t let_178 = fifo_ref_0.val_30;
      const int16_t let_179 = fifo_ref_0.val_30;
      const int16_t let_180 = fifo_ref_0.val_30;
      const int16_t let_181 = fifo_ref_0.val_31;
      const int16_t let_182 = fifo_ref_0.val_31;
      const int16_t let_183 = fifo_ref_0.val_31;
      const int16_t let_184 = fifo_ref_0.val_31;
      const int16_t let_185 = fifo_ref_0.val_31;
      const int16_t let_186 = fifo_ref_0.val_31;
      const int16_t let_187 = let_0_delayed_32;
      const int16_t let_188 = let_187;
      const int16_t let_189 = let_187;
      const int16_t let_190 = let_187;
      const int16_t let_191 = let_6_delayed_1;
      const int16_t let_192 = let_191;
      const int16_t let_193 = let_191;
      const int16_t let_194 = let_191;
      const int16_t let_195 = let_191;
      const int16_t let_196 = let_9_delayed_32;
      const int16_t let_197 = let_196;
      const int16_t let_198 = let_196;
      const int16_t let_199 = let_196;
      const int16_t let_200 = let_15_delayed_1;
      const int16_t let_201 = let_200;
      const int16_t let_202 = let_200;
      const int16_t let_203 = let_200;
      const int16_t let_204 = let_19_delayed_32;
      const int16_t let_205 = let_204;
      const int16_t let_206 = let_204;
      const int16_t let_207 = let_204;
      const int16_t let_208 = let_25_delayed_32;
      const int16_t let_209 = let_208;
      const int16_t let_210 = let_208;
      const int16_t let_211 = let_208;
      const int16_t let_212 = let_31_delayed_32;
      const int16_t let_213 = let_212;
      const int16_t let_214 = let_212;
      const int16_t let_215 = let_212;
      const int16_t let_216 = let_37_delayed_32;
      const int16_t let_217 = let_216;
      const int16_t let_218 = let_216;
      const int16_t let_219 = let_216;
      const int16_t let_220 = let_43_delayed_32;
      const int16_t let_221 = let_220;
      const int16_t let_222 = let_220;
      const int16_t let_223 = let_220;
      const int16_t let_224 = let_49_delayed_32;
      const int16_t let_225 = let_224;
      const int16_t let_226 = let_224;
      const int16_t let_227 = let_224;
      const int16_t let_228 = let_55_delayed_32;
      const int16_t let_229 = let_228;
      const int16_t let_230 = let_228;
      const int16_t let_231 = let_228;
      const int16_t let_232 = let_61_delayed_32;
      const int16_t let_233 = let_232;
      const int16_t let_234 = let_232;
      const int16_t let_235 = let_232;
      const int16_t let_236 = let_67_delayed_32;
      const int16_t let_237 = let_236;
      const int16_t let_238 = let_236;
      const int16_t let_239 = let_236;
      const int16_t let_240 = let_73_delayed_32;
      const int16_t let_241 = let_240;
      const int16_t let_242 = let_240;
      const int16_t let_243 = let_240;
      const int16_t let_244 = let_79_delayed_32;
      const int16_t let_245 = let_244;
      const int16_t let_246 = let_244;
      const int16_t let_247 = let_244;
      const int16_t let_248 = let_85_delayed_32;
      const int16_t let_249 = let_248;
      const int16_t let_250 = let_248;
      const int16_t let_251 = let_248;
      const int16_t let_252 = let_91_delayed_32;
      const int16_t let_253 = let_252;
      const int16_t let_254 = let_252;
      const int16_t let_255 = let_252;
      const int16_t let_256 = let_97_delayed_32;
      const int16_t let_257 = let_256;
      const int16_t let_258 = let_256;
      const int16_t let_259 = let_256;
      const int16_t let_260 = let_103_delayed_32;
      const int16_t let_261 = let_260;
      const int16_t let_262 = let_260;
      const int16_t let_263 = let_260;
      const int16_t let_264 = let_109_delayed_32;
      const int16_t let_265 = let_264;
      const int16_t let_266 = let_264;
      const int16_t let_267 = let_264;
      const int16_t let_268 = let_115_delayed_32;
      const int16_t let_269 = let_268;
      const int16_t let_270 = let_268;
      const int16_t let_271 = let_268;
      const int16_t let_272 = let_121_delayed_32;
      const int16_t let_273 = let_272;
      const int16_t let_274 = let_272;
      const int16_t let_275 = let_272;
      const int16_t let_276 = let_127_delayed_32;
      const int16_t let_277 = let_276;
      const int16_t let_278 = let_276;
      const int16_t let_279 = let_276;
      const int16_t let_280 = let_133_delayed_32;
      const int16_t let_281 = let_280;
      const int16_t let_282 = let_280;
      const int16_t let_283 = let_280;
      const int16_t let_284 = let_139_delayed_32;
      const int16_t let_285 = let_284;
      const int16_t let_286 = let_284;
      const int16_t let_287 = let_284;
      const int16_t let_288 = let_145_delayed_32;
      const int16_t let_289 = let_288;
      const int16_t let_290 = let_288;
      const int16_t let_291 = let_288;
      const int16_t let_292 = let_151_delayed_32;
      const int16_t let_293 = let_292;
      const int16_t let_294 = let_292;
      const int16_t let_295 = let_292;
      const int16_t let_296 = let_157_delayed_32;
      const int16_t let_297 = let_296;
      const int16_t let_298 = let_296;
      const int16_t let_299 = let_296;
      const int16_t let_300 = let_163_delayed_32;
      const int16_t let_301 = let_300;
      const int16_t let_302 = let_300;
      const int16_t let_303 = let_300;
      const int16_t let_304 = let_169_delayed_32;
      const int16_t let_305 = let_304;
      const int16_t let_306 = let_304;
      const int16_t let_307 = let_304;
      const int16_t let_308 = let_175_delayed_32;
      const int16_t let_309 = let_308;
      const int16_t let_310 = let_308;
      const int16_t let_311 = let_308;
      const int16_t let_312 = let_181_delayed_32;
      const int16_t let_313 = let_312;
      const int16_t let_314 = let_312;
      const int16_t let_315 = let_312;
      const int16_t let_316 = let_188_delayed_32;
      const int16_t let_317 = let_316;
      const int16_t let_318 = let_316;
      const int16_t let_319 = let_316;
      const int16_t let_320 = let_316;
      const int16_t let_321 = let_316;
      const int16_t let_322 = let_192_delayed_31;
      const int16_t let_323 = let_322;
      const int16_t let_324 = let_322;
      const int16_t let_325 = let_197_delayed_32;
      const int16_t let_326 = let_325;
      const int16_t let_327 = let_325;
      const int16_t let_328 = let_325;
      const int16_t let_329 = let_325;
      const int16_t let_330 = let_325;
      const int16_t let_331 = let_201_delayed_31;
      const int16_t let_332 = let_331;
      const int16_t let_333 = let_331;
      const int16_t let_334 = let_205_delayed_32;
      const int16_t let_335 = let_334;
      const int16_t let_336 = let_334;
      const int16_t let_337 = let_334;
      const int16_t let_338 = let_334;
      const int16_t let_339 = let_334;
      const int16_t let_340 = (int16_t)((let_318 - let_335) + ((let_190 - let_206) * 3) + (let_2 - let_20));
      const uint16_t let_341 = (uint16_t)((let_22 - let_337) + ((let_13 - let_329) * 3) + (let_5 - let_321));
      const int16_t let_342 = let_340;
      const uint16_t let_343 = let_341;
      const int16_t let_344 = let_209_delayed_32;
      const int16_t let_345 = let_344;
      const int16_t let_346 = let_344;
      const int16_t let_347 = let_344;
      const int16_t let_348 = let_344;
      const int16_t let_349 = let_344;
      const int16_t let_350 = (int16_t)((let_327 - let_345) + ((let_199 - let_210) * 3) + (let_11 - let_26));
      const uint16_t let_351 = (uint16_t)((let_28 - let_347) + ((let_23 - let_338) * 3) + (let_14 - let_330));
      const int16_t let_352 = let_350;
      const uint16_t let_353 = let_351;
      const int16_t let_354 = let_213_delayed_32;
      const int16_t let_355 = let_354;
      const int16_t let_356 = let_354;
      const int16_t let_357 = let_354;
      const int16_t let_358 = let_354;
      const int16_t let_359 = let_354;
      const int16_t let_360 = (int16_t)((let_336 - let_355) + ((let_207 - let_214) * 3) + (let_21 - let_32));
      const uint16_t let_361 = (uint16_t)((let_34 - let_357) + ((let_29 - let_348) * 3) + (let_24 - let_339));
      const int16_t let_362 = let_360;
      const uint16_t let_363 = let_361;
      const int16_t let_364 = let_217_delayed_32;
      const int16_t let_365 = let_364;
      const int16_t let_366 = let_364;
      const int16_t let_367 = let_364;
      const int16_t let_368 = let_364;
      const int16_t let_369 = let_364;
      const int16_t let_370 = (int16_t)((let_346 - let_365) + ((let_211 - let_218) * 3) + (let_27 - let_38));
      const uint16_t let_371 = (uint16_t)((let_40 - let_367) + ((let_35 - let_358) * 3) + (let_30 - let_349));
      const int16_t let_372 = let_370;
      const uint16_t let_373 = let_371;
      const int16_t let_374 = let_221_delayed_32;
      const int16_t let_375 = let_374;
      const int16_t let_376 = let_374;
      const int16_t let_377 = let_374;
      const int16_t let_378 = let_374;
      const int16_t let_379 = let_374;
      const int16_t let_380 = (int16_t)((let_356 - let_375) + ((let_215 - let_222) * 3) + (let_33 - let_44));
      const uint16_t let_381 = (uint16_t)((let_46 - let_377) + ((let_41 - let_368) * 3) + (let_36 - let_359));
      const int16_t let_382 = let_380;
      const uint16_t let_383 = let_381;
      const int16_t let_384 = let_225_delayed_32;
      const int16_t let_385 = let_384;
      const int16_t let_386 = let_384;
      const int16_t let_387 = let_384;
      const int16_t let_388 = let_384;
      const int16_t let_389 = let_384;
      const int16_t let_390 = (int16_t)((let_366 - let_385) + ((let_219 - let_226) * 3) + (let_39 - let_50));
      const uint16_t let_391 = (uint16_t)((let_52 - let_387) + ((let_47 - let_378) * 3) + (let_42 - let_369));
      const int16_t let_392 = let_390;
      const uint16_t let_393 = let_391;
      const int16_t let_394 = let_229_delayed_32;
      const int16_t let_395 = let_394;
      const int16_t let_396 = let_394;
      const int16_t let_397 = let_394;
      const int16_t let_398 = let_394;
      const int16_t let_399 = let_394;
      const int16_t let_400 = (int16_t)((let_376 - let_395) + ((let_223 - let_230) * 3) + (let_45 - let_56));
      const uint16_t let_401 = (uint16_t)((let_58 - let_397) + ((let_53 - let_388) * 3) + (let_48 - let_379));
      const int16_t let_402 = let_400;
      const uint16_t let_403 = let_401;
      const int16_t let_404 = let_233_delayed_32;
      const int16_t let_405 = let_404;
      const int16_t let_406 = let_404;
      const int16_t let_407 = let_404;
      const int16_t let_408 = let_404;
      const int16_t let_409 = let_404;
      const int16_t let_410 = (int16_t)((let_386 - let_405) + ((let_227 - let_234) * 3) + (let_51 - let_62));
      const uint16_t let_411 = (uint16_t)((let_64 - let_407) + ((let_59 - let_398) * 3) + (let_54 - let_389));
      const int16_t let_412 = let_410;
      const uint16_t let_413 = let_411;
      const int16_t let_414 = let_237_delayed_32;
      const int16_t let_415 = let_414;
      const int16_t let_416 = let_414;
      const int16_t let_417 = let_414;
      const int16_t let_418 = let_414;
      const int16_t let_419 = let_414;
      const int16_t let_420 = (int16_t)((let_396 - let_415) + ((let_231 - let_238) * 3) + (let_57 - let_68));
      const uint16_t let_421 = (uint16_t)((let_70 - let_417) + ((let_65 - let_408) * 3) + (let_60 - let_399));
      const int16_t let_422 = let_420;
      const uint16_t let_423 = let_421;
      const int16_t let_424 = let_241_delayed_32;
      const int16_t let_425 = let_424;
      const int16_t let_426 = let_424;
      const int16_t let_427 = let_424;
      const int16_t let_428 = let_424;
      const int16_t let_429 = let_424;
      const int16_t let_430 = (int16_t)((let_406 - let_425) + ((let_235 - let_242) * 3) + (let_63 - let_74));
      const uint16_t let_431 = (uint16_t)((let_76 - let_427) + ((let_71 - let_418) * 3) + (let_66 - let_409));
      const int16_t let_432 = let_430;
      const uint16_t let_433 = let_431;
      const int16_t let_434 = let_245_delayed_32;
      const int16_t let_435 = let_434;
      const int16_t let_436 = let_434;
      const int16_t let_437 = let_434;
      const int16_t let_438 = let_434;
      const int16_t let_439 = let_434;
      const int16_t let_440 = (int16_t)((let_416 - let_435) + ((let_239 - let_246) * 3) + (let_69 - let_80));
      const uint16_t let_441 = (uint16_t)((let_82 - let_437) + ((let_77 - let_428) * 3) + (let_72 - let_419));
      const int16_t let_442 = let_440;
      const uint16_t let_443 = let_441;
      const int16_t let_444 = let_249_delayed_32;
      const int16_t let_445 = let_444;
      const int16_t let_446 = let_444;
      const int16_t let_447 = let_444;
      const int16_t let_448 = let_444;
      const int16_t let_449 = let_444;
      const int16_t let_450 = (int16_t)((let_426 - let_445) + ((let_243 - let_250) * 3) + (let_75 - let_86));
      const uint16_t let_451 = (uint16_t)((let_88 - let_447) + ((let_83 - let_438) * 3) + (let_78 - let_429));
      const int16_t let_452 = let_450;
      const uint16_t let_453 = let_451;
      const int16_t let_454 = let_253_delayed_32;
      const int16_t let_455 = let_454;
      const int16_t let_456 = let_454;
      const int16_t let_457 = let_454;
      const int16_t let_458 = let_454;
      const int16_t let_459 = let_454;
      const int16_t let_460 = (int16_t)((let_436 - let_455) + ((let_247 - let_254) * 3) + (let_81 - let_92));
      const uint16_t let_461 = (uint16_t)((let_94 - let_457) + ((let_89 - let_448) * 3) + (let_84 - let_439));
      const int16_t let_462 = let_460;
      const uint16_t let_463 = let_461;
      const int16_t let_464 = let_257_delayed_32;
      const int16_t let_465 = let_464;
      const int16_t let_466 = let_464;
      const int16_t let_467 = let_464;
      const int16_t let_468 = let_464;
      const int16_t let_469 = let_464;
      const int16_t let_470 = (int16_t)((let_446 - let_465) + ((let_251 - let_258) * 3) + (let_87 - let_98));
      const uint16_t let_471 = (uint16_t)((let_100 - let_467) + ((let_95 - let_458) * 3) + (let_90 - let_449));
      const int16_t let_472 = let_470;
      const uint16_t let_473 = let_471;
      const int16_t let_474 = let_261_delayed_32;
      const int16_t let_475 = let_474;
      const int16_t let_476 = let_474;
      const int16_t let_477 = let_474;
      const int16_t let_478 = let_474;
      const int16_t let_479 = let_474;
      const int16_t let_480 = (int16_t)((let_456 - let_475) + ((let_255 - let_262) * 3) + (let_93 - let_104));
      const uint16_t let_481 = (uint16_t)((let_106 - let_477) + ((let_101 - let_468) * 3) + (let_96 - let_459));
      const int16_t let_482 = let_480;
      const uint16_t let_483 = let_481;
      const int16_t let_484 = let_265_delayed_32;
      const int16_t let_485 = let_484;
      const int16_t let_486 = let_484;
      const int16_t let_487 = let_484;
      const int16_t let_488 = let_484;
      const int16_t let_489 = let_484;
      const int16_t let_490 = (int16_t)((let_466 - let_485) + ((let_259 - let_266) * 3) + (let_99 - let_110));
      const uint16_t let_491 = (uint16_t)((let_112 - let_487) + ((let_107 - let_478) * 3) + (let_102 - let_469));
      const int16_t let_492 = let_490;
      const uint16_t let_493 = let_491;
      const int16_t let_494 = let_269_delayed_32;
      const int16_t let_495 = let_494;
      const int16_t let_496 = let_494;
      const int16_t let_497 = let_494;
      const int16_t let_498 = let_494;
      const int16_t let_499 = let_494;
      const int16_t let_500 = (int16_t)((let_476 - let_495) + ((let_263 - let_270) * 3) + (let_105 - let_116));
      const uint16_t let_501 = (uint16_t)((let_118 - let_497) + ((let_113 - let_488) * 3) + (let_108 - let_479));
      const int16_t let_502 = let_500;
      const uint16_t let_503 = let_501;
      const int16_t let_504 = let_273_delayed_32;
      const int16_t let_505 = let_504;
      const int16_t let_506 = let_504;
      const int16_t let_507 = let_504;
      const int16_t let_508 = let_504;
      const int16_t let_509 = let_504;
      const int16_t let_510 = (int16_t)((let_486 - let_505) + ((let_267 - let_274) * 3) + (let_111 - let_122));
      const uint16_t let_511 = (uint16_t)((let_124 - let_507) + ((let_119 - let_498) * 3) + (let_114 - let_489));
      const int16_t let_512 = let_510;
      const uint16_t let_513 = let_511;
      const int16_t let_514 = let_277_delayed_32;
      const int16_t let_515 = let_514;
      const int16_t let_516 = let_514;
      const int16_t let_517 = let_514;
      const int16_t let_518 = let_514;
      const int16_t let_519 = let_514;
      const int16_t let_520 = (int16_t)((let_496 - let_515) + ((let_271 - let_278) * 3) + (let_117 - let_128));
      const uint16_t let_521 = (uint16_t)((let_130 - let_517) + ((let_125 - let_508) * 3) + (let_120 - let_499));
      const int16_t let_522 = let_520;
      const uint16_t let_523 = let_521;
      const int16_t let_524 = let_281_delayed_32;
      const int16_t let_525 = let_524;
      const int16_t let_526 = let_524;
      const int16_t let_527 = let_524;
      const int16_t let_528 = let_524;
      const int16_t let_529 = let_524;
      const int16_t let_530 = (int16_t)((let_506 - let_525) + ((let_275 - let_282) * 3) + (let_123 - let_134));
      const uint16_t let_531 = (uint16_t)((let_136 - let_527) + ((let_131 - let_518) * 3) + (let_126 - let_509));
      const int16_t let_532 = let_530;
      const uint16_t let_533 = let_531;
      const int16_t let_534 = let_285_delayed_32;
      const int16_t let_535 = let_534;
      const int16_t let_536 = let_534;
      const int16_t let_537 = let_534;
      const int16_t let_538 = let_534;
      const int16_t let_539 = let_534;
      const int16_t let_540 = (int16_t)((let_516 - let_535) + ((let_279 - let_286) * 3) + (let_129 - let_140));
      const uint16_t let_541 = (uint16_t)((let_142 - let_537) + ((let_137 - let_528) * 3) + (let_132 - let_519));
      const int16_t let_542 = let_540;
      const uint16_t let_543 = let_541;
      const int16_t let_544 = let_289_delayed_32;
      const int16_t let_545 = let_544;
      const int16_t let_546 = let_544;
      const int16_t let_547 = let_544;
      const int16_t let_548 = let_544;
      const int16_t let_549 = let_544;
      const int16_t let_550 = (int16_t)((let_526 - let_545) + ((let_283 - let_290) * 3) + (let_135 - let_146));
      const uint16_t let_551 = (uint16_t)((let_148 - let_547) + ((let_143 - let_538) * 3) + (let_138 - let_529));
      const int16_t let_552 = let_550;
      const uint16_t let_553 = let_551;
      const int16_t let_554 = let_293_delayed_32;
      const int16_t let_555 = let_554;
      const int16_t let_556 = let_554;
      const int16_t let_557 = let_554;
      const int16_t let_558 = let_554;
      const int16_t let_559 = let_554;
      const int16_t let_560 = (int16_t)((let_536 - let_555) + ((let_287 - let_294) * 3) + (let_141 - let_152));
      const uint16_t let_561 = (uint16_t)((let_154 - let_557) + ((let_149 - let_548) * 3) + (let_144 - let_539));
      const int16_t let_562 = let_560;
      const uint16_t let_563 = let_561;
      const int16_t let_564 = let_297_delayed_32;
      const int16_t let_565 = let_564;
      const int16_t let_566 = let_564;
      const int16_t let_567 = let_564;
      const int16_t let_568 = let_564;
      const int16_t let_569 = let_564;
      const int16_t let_570 = (int16_t)((let_546 - let_565) + ((let_291 - let_298) * 3) + (let_147 - let_158));
      const uint16_t let_571 = (uint16_t)((let_160 - let_567) + ((let_155 - let_558) * 3) + (let_150 - let_549));
      const int16_t let_572 = let_570;
      const uint16_t let_573 = let_571;
      const int16_t let_574 = let_301_delayed_32;
      const int16_t let_575 = let_574;
      const int16_t let_576 = let_574;
      const int16_t let_577 = let_574;
      const int16_t let_578 = let_574;
      const int16_t let_579 = let_574;
      const int16_t let_580 = (int16_t)((let_556 - let_575) + ((let_295 - let_302) * 3) + (let_153 - let_164));
      const uint16_t let_581 = (uint16_t)((let_166 - let_577) + ((let_161 - let_568) * 3) + (let_156 - let_559));
      const int16_t let_582 = let_580;
      const uint16_t let_583 = let_581;
      const int16_t let_584 = let_305_delayed_32;
      const int16_t let_585 = let_584;
      const int16_t let_586 = let_584;
      const int16_t let_587 = let_584;
      const int16_t let_588 = let_584;
      const int16_t let_589 = let_584;
      const int16_t let_590 = (int16_t)((let_566 - let_585) + ((let_299 - let_306) * 3) + (let_159 - let_170));
      const uint16_t let_591 = (uint16_t)((let_172 - let_587) + ((let_167 - let_578) * 3) + (let_162 - let_569));
      const int16_t let_592 = let_590;
      const uint16_t let_593 = let_591;
      const int16_t let_594 = let_309_delayed_32;
      const int16_t let_595 = let_594;
      const int16_t let_596 = let_594;
      const int16_t let_597 = let_594;
      const int16_t let_598 = let_594;
      const int16_t let_599 = let_594;
      const int16_t let_600 = (int16_t)((let_576 - let_595) + ((let_303 - let_310) * 3) + (let_165 - let_176));
      const uint16_t let_601 = (uint16_t)((let_178 - let_597) + ((let_173 - let_588) * 3) + (let_168 - let_579));
      const int16_t let_602 = let_600;
      const uint16_t let_603 = let_601;
      const int16_t let_604 = let_313_delayed_32;
      const int16_t let_605 = let_604;
      const int16_t let_606 = let_604;
      const int16_t let_607 = let_604;
      const int16_t let_608 = let_604;
      const int16_t let_609 = let_604;
      const int16_t let_610 = (int16_t)((let_586 - let_605) + ((let_307 - let_314) * 3) + (let_171 - let_182));
      const uint16_t let_611 = (uint16_t)((let_184 - let_607) + ((let_179 - let_598) * 3) + (let_174 - let_589));
      const int16_t let_612 = let_610;
      const uint16_t let_613 = let_611;
      const int16_t let_614 = let_323_delayed_1;
      const int16_t let_615 = let_614;
      const int16_t let_616 = let_614;
      const int16_t let_617 = let_332_delayed_1;
      const int16_t let_618 = let_617;
      const int16_t let_619 = let_617;
      const int16_t let_620 = let_615_delayed_31;
      const int16_t let_621 = let_620;
      const int16_t let_622 = let_620;
      const int16_t let_623 = let_620;
      const int16_t let_624 = (int16_t)((let_622 - let_317) + ((let_324 - let_189) * 3) + (let_7 - let_1));
      const int16_t let_625 = let_624;
      const int16_t let_626 = let_618_delayed_31;
      const int16_t let_627 = let_626;
      const int16_t let_628 = let_626;
      const int16_t let_629 = let_626;
      const int16_t let_630 = let_626;
      const uint16_t let_631 = (uint16_t)((let_3 - let_319) + ((let_17 - let_629) * 3) + (let_8 - let_623));
      const uint16_t let_632 = (uint16_t)((let_12 - let_328) + ((let_4 - let_320) * 3) + (let_18 - let_630));
      const int16_t let_633 = (int16_t)((let_628 - let_326) + ((let_333 - let_198) * 3) + (let_16 - let_10));
      const uint16_t let_634 = let_631;
      const uint16_t let_635 = let_632;
      const int16_t let_636 = let_633;
      const int16_t let_637 = let_621_delayed_1;
      const int16_t let_638 = let_637;
      const int16_t let_639 = let_637;
      const int16_t let_640 = let_637;
      const int16_t let_641 = (int16_t)((let_596 - let_638) + ((let_311 - let_616) * 3) + (let_177 - let_193));
      const uint16_t let_642 = (uint16_t)((let_194 - let_639) + ((let_185 - let_608) * 3) + (let_180 - let_599));
      const int16_t let_643 = let_641;
      const uint16_t let_644 = let_642;
      const int16_t let_645 = let_627_delayed_1;
      const int16_t let_646 = let_645;
      const int16_t let_647 = let_645;
      const int16_t let_648 = (int16_t)((let_606 - let_646) + ((let_315 - let_619) * 3) + (let_183 - let_202));
      const uint16_t let_649 = (uint16_t)((let_203 - let_647) + ((let_195 - let_640) * 3) + (let_186 - let_609));
      const int16_t let_650 = let_648;
      const uint16_t let_651 = let_649;
      WriteData(fifo_st_0, haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t({(uint16_t)(65535 - ((let_342 * let_342) + (let_343 * let_343))), (uint16_t)(65535 - ((let_352 * let_352) + (let_353 * let_353))), (uint16_t)(65535 - ((let_362 * let_362) + (let_363 * let_363))), (uint16_t)(65535 - ((let_372 * let_372) + (let_373 * let_373))), (uint16_t)(65535 - ((let_382 * let_382) + (let_383 * let_383))), (uint16_t)(65535 - ((let_392 * let_392) + (let_393 * let_393))), (uint16_t)(65535 - ((let_402 * let_402) + (let_403 * let_403))), (uint16_t)(65535 - ((let_412 * let_412) + (let_413 * let_413))), (uint16_t)(65535 - ((let_422 * let_422) + (let_423 * let_423))), (uint16_t)(65535 - ((let_432 * let_432) + (let_433 * let_433))), (uint16_t)(65535 - ((let_442 * let_442) + (let_443 * let_443))), (uint16_t)(65535 - ((let_452 * let_452) + (let_453 * let_453))), (uint16_t)(65535 - ((let_462 * let_462) + (let_463 * let_463))), (uint16_t)(65535 - ((let_472 * let_472) + (let_473 * let_473))), (uint16_t)(65535 - ((let_482 * let_482) + (let_483 * let_483))), (uint16_t)(65535 - ((let_492 * let_492) + (let_493 * let_493))), (uint16_t)(65535 - ((let_502 * let_502) + (let_503 * let_503))), (uint16_t)(65535 - ((let_512 * let_512) + (let_513 * let_513))), (uint16_t)(65535 - ((let_522 * let_522) + (let_523 * let_523))), (uint16_t)(65535 - ((let_532 * let_532) + (let_533 * let_533))), (uint16_t)(65535 - ((let_542 * let_542) + (let_543 * let_543))), (uint16_t)(65535 - ((let_552 * let_552) + (let_553 * let_553))), (uint16_t)(65535 - ((let_562 * let_562) + (let_563 * let_563))), (uint16_t)(65535 - ((let_572 * let_572) + (let_573 * let_573))), (uint16_t)(65535 - ((let_582 * let_582) + (let_583 * let_583))), (uint16_t)(65535 - ((let_592 * let_592) + (let_593 * let_593))), (uint16_t)(65535 - ((let_602 * let_602) + (let_603 * let_603))), (uint16_t)(65535 - ((let_612 * let_612) + (let_613 * let_613))), (uint16_t)(65535 - ((let_625 * let_625) + (let_634 * let_634))), (uint16_t)(65535 - ((let_636 * let_636) + (let_635 * let_635))), (uint16_t)(65535 - ((let_643 * let_643) + (let_644 * let_644))), (uint16_t)(65535 - ((let_650 * let_650) + (let_651 * let_651)))}), enabled);
      let_0_delayed_32_buf[ptr_delay_32] = let_0;
      let_6_delayed_1_buf[ptr_delay_1] = let_6;
      let_9_delayed_32_buf[ptr_delay_32] = let_9;
      let_15_delayed_1_buf[ptr_delay_1] = let_15;
      let_19_delayed_32_buf[ptr_delay_32] = let_19;
      let_25_delayed_32_buf[ptr_delay_32] = let_25;
      let_31_delayed_32_buf[ptr_delay_32] = let_31;
      let_37_delayed_32_buf[ptr_delay_32] = let_37;
      let_43_delayed_32_buf[ptr_delay_32] = let_43;
      let_49_delayed_32_buf[ptr_delay_32] = let_49;
      let_55_delayed_32_buf[ptr_delay_32] = let_55;
      let_61_delayed_32_buf[ptr_delay_32] = let_61;
      let_67_delayed_32_buf[ptr_delay_32] = let_67;
      let_73_delayed_32_buf[ptr_delay_32] = let_73;
      let_79_delayed_32_buf[ptr_delay_32] = let_79;
      let_85_delayed_32_buf[ptr_delay_32] = let_85;
      let_91_delayed_32_buf[ptr_delay_32] = let_91;
      let_97_delayed_32_buf[ptr_delay_32] = let_97;
      let_103_delayed_32_buf[ptr_delay_32] = let_103;
      let_109_delayed_32_buf[ptr_delay_32] = let_109;
      let_115_delayed_32_buf[ptr_delay_32] = let_115;
      let_121_delayed_32_buf[ptr_delay_32] = let_121;
      let_127_delayed_32_buf[ptr_delay_32] = let_127;
      let_133_delayed_32_buf[ptr_delay_32] = let_133;
      let_139_delayed_32_buf[ptr_delay_32] = let_139;
      let_145_delayed_32_buf[ptr_delay_32] = let_145;
      let_151_delayed_32_buf[ptr_delay_32] = let_151;
      let_157_delayed_32_buf[ptr_delay_32] = let_157;
      let_163_delayed_32_buf[ptr_delay_32] = let_163;
      let_169_delayed_32_buf[ptr_delay_32] = let_169;
      let_175_delayed_32_buf[ptr_delay_32] = let_175;
      let_181_delayed_32_buf[ptr_delay_32] = let_181;
      let_188_delayed_32_buf[ptr_delay_32] = let_188;
      let_192_delayed_31_buf[ptr_delay_31] = let_192;
      let_197_delayed_32_buf[ptr_delay_32] = let_197;
      let_201_delayed_31_buf[ptr_delay_31] = let_201;
      let_205_delayed_32_buf[ptr_delay_32] = let_205;
      let_209_delayed_32_buf[ptr_delay_32] = let_209;
      let_213_delayed_32_buf[ptr_delay_32] = let_213;
      let_217_delayed_32_buf[ptr_delay_32] = let_217;
      let_221_delayed_32_buf[ptr_delay_32] = let_221;
      let_225_delayed_32_buf[ptr_delay_32] = let_225;
      let_229_delayed_32_buf[ptr_delay_32] = let_229;
      let_233_delayed_32_buf[ptr_delay_32] = let_233;
      let_237_delayed_32_buf[ptr_delay_32] = let_237;
      let_241_delayed_32_buf[ptr_delay_32] = let_241;
      let_245_delayed_32_buf[ptr_delay_32] = let_245;
      let_249_delayed_32_buf[ptr_delay_32] = let_249;
      let_253_delayed_32_buf[ptr_delay_32] = let_253;
      let_257_delayed_32_buf[ptr_delay_32] = let_257;
      let_261_delayed_32_buf[ptr_delay_32] = let_261;
      let_265_delayed_32_buf[ptr_delay_32] = let_265;
      let_269_delayed_32_buf[ptr_delay_32] = let_269;
      let_273_delayed_32_buf[ptr_delay_32] = let_273;
      let_277_delayed_32_buf[ptr_delay_32] = let_277;
      let_281_delayed_32_buf[ptr_delay_32] = let_281;
      let_285_delayed_32_buf[ptr_delay_32] = let_285;
      let_289_delayed_32_buf[ptr_delay_32] = let_289;
      let_293_delayed_32_buf[ptr_delay_32] = let_293;
      let_297_delayed_32_buf[ptr_delay_32] = let_297;
      let_301_delayed_32_buf[ptr_delay_32] = let_301;
      let_305_delayed_32_buf[ptr_delay_32] = let_305;
      let_309_delayed_32_buf[ptr_delay_32] = let_309;
      let_313_delayed_32_buf[ptr_delay_32] = let_313;
      let_323_delayed_1_buf[ptr_delay_1] = let_323;
      let_332_delayed_1_buf[ptr_delay_1] = let_332;
      let_615_delayed_31_buf[ptr_delay_31] = let_615;
      let_618_delayed_31_buf[ptr_delay_31] = let_618;
      let_621_delayed_1_buf[ptr_delay_1] = let_621;
      let_627_delayed_1_buf[ptr_delay_1] = let_627;
      ptr_delay_32 < 31 ? (++ptr_delay_32) : (ptr_delay_32 = 0);
      ptr_delay_1 < 0 ? (++ptr_delay_1) : (ptr_delay_1 = 0);
      ptr_delay_31 < 30 ? (++ptr_delay_31) : (ptr_delay_31 = 0);
    } // if not empty
  } // for module_1
} // Module1Func

void Module2Func(
  /*output*/ hls::stream<Data<ap_uint<512>>>& dram_mag_bank_1_fifo, 
  /* input*/ hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>>& fifo_ld_0)
{
#pragma HLS aggregate bit variable = dram_mag_bank_1_fifo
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
      ap_uint<512> dram_mag_bank_1_buf;
      const bool fifo_ref_0_enable = ReadData(fifo_ref_0, fifo_ld_0);
      const bool enabled = fifo_ref_0_enable;
      enable = enabled;
      dram_mag_bank_1_buf(479, 464) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_0);
      dram_mag_bank_1_buf(463, 448) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_1);
      dram_mag_bank_1_buf(447, 432) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_2);
      dram_mag_bank_1_buf(431, 416) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_3);
      dram_mag_bank_1_buf(415, 400) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_4);
      dram_mag_bank_1_buf(399, 384) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_5);
      dram_mag_bank_1_buf(383, 368) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_6);
      dram_mag_bank_1_buf(367, 352) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_7);
      dram_mag_bank_1_buf(351, 336) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_8);
      dram_mag_bank_1_buf(335, 320) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_9);
      dram_mag_bank_1_buf(319, 304) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_10);
      dram_mag_bank_1_buf(303, 288) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_11);
      dram_mag_bank_1_buf(287, 272) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_12);
      dram_mag_bank_1_buf(271, 256) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_13);
      dram_mag_bank_1_buf(255, 240) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_14);
      dram_mag_bank_1_buf(239, 224) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_15);
      dram_mag_bank_1_buf(223, 208) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_16);
      dram_mag_bank_1_buf(207, 192) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_17);
      dram_mag_bank_1_buf(191, 176) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_18);
      dram_mag_bank_1_buf(175, 160) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_19);
      dram_mag_bank_1_buf(159, 144) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_20);
      dram_mag_bank_1_buf(143, 128) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_21);
      dram_mag_bank_1_buf(127, 112) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_22);
      dram_mag_bank_1_buf(111, 96) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_23);
      dram_mag_bank_1_buf(95, 80) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_24);
      dram_mag_bank_1_buf(79, 64) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_25);
      dram_mag_bank_1_buf(63, 48) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_26);
      dram_mag_bank_1_buf(47, 32) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_27);
      dram_mag_bank_1_buf(511, 496) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_28);
      dram_mag_bank_1_buf(495, 480) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_29);
      dram_mag_bank_1_buf(31, 16) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_30);
      dram_mag_bank_1_buf(15, 0) = Reinterpret<ap_uint<16>>(fifo_ref_0.val_31);
      WriteData(dram_mag_bank_1_fifo, dram_mag_bank_1_buf, enabled);
    } // if not empty
  } // for module_2
} // Module2Func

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

  hls::stream<Data<haoda_tuple_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t_int16_t>> from_img_bank_0_to_module_0("from_img_bank_0_to_module_0");
#pragma HLS stream variable = from_img_bank_0_to_module_0 depth = 7
#pragma HLS aggregate bit variable = from_img_bank_0_to_module_0
  hls::stream<Data<haoda_tuple_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t_uint16_t>> from_module_0_to_mag_bank_1("from_module_0_to_mag_bank_1");
#pragma HLS stream variable = from_module_0_to_mag_bank_1 depth = 5
#pragma HLS aggregate bit variable = from_module_0_to_mag_bank_1

#pragma HLS dataflow
  BurstRead(bank_0_img_buf, bank_0_img, coalesced_data_num);
  Module0Func(
      /*output*/ from_img_bank_0_to_module_0, 
      /* input*/ bank_0_img_buf);
  Module1Func(
      /*output*/ from_module_0_to_mag_bank_1, 
      /* input*/ from_img_bank_0_to_module_0);
  Module2Func(
      /*output*/ bank_1_mag_buf, 
      /* input*/ from_module_0_to_mag_bank_1);
  BurstWrite(bank_1_mag, bank_1_mag_buf, coalesced_data_num);
}

}  // extern "C"
