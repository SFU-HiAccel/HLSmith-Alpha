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
cluster: none
*/

// stencil window size: (19, 19)
// stencil distace: 18450
// data layout is documented at
// https://github.com/Blaok/soda/blob/master/docs/data-layout.md

#include <cassert>
#include <cfloat>
#include <cmath>
#include <cstdbool>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>

#include <frt.h>
#include <ap_int.h>

using std::clog;
using std::endl;
using std::regex;
using std::regex_match;
using std::string;
using std::unique_ptr;
using std::unordered_map;
using std::vector;

// C++ binding
extern "C" {
void erosion_kernel(
  ap_uint<512>* bank_1_output,
  ap_uint<512>* bank_0_input,
  uint64_t coalesced_data_num);
}  // extern "C"

namespace soda {
namespace app {
// app-specific constants
constexpr int kStencilDim0 = 19;
constexpr int kStencilDim1 = 19;
constexpr int kStencilDistance = 18450;
constexpr int kWidth_input = 16;
constexpr int kWidth_output = 16;

// type alias
using Type_input = int16_t;
using Type_output = int16_t;

int erosion(
  const Type_input* var_input_ptr, 
  const int32_t var_input_extent[2], 
  const int32_t var_input_stride[2], 
  const int32_t var_input_min[2], 
  Type_output* var_output_ptr, 
  const int32_t var_output_extent[2], 
  const int32_t var_output_stride[2], 
  const int32_t var_output_min[2], 
  const char* bitstream, 
  const int burst_width = 512, 
  const int tile_size_0 = 1024, 
  const int unroll_factor = 32)
{
#ifdef SODA_CPP_BINDING
  // C++ binding only supports a fixed number of banks
  int bank_count_input = 1;
  int bank_count_output = 1;
#else  // SODA_CPP_BINDING
  // load bitstream
  auto instance = fpga::Instance(bitstream);
  auto args_info = instance.GetArgsInfo();
  // find out how many banks are used for each tensor
  int bank_count_input = 0;
  int bank_count_output = 0;
  const regex regex_input(R"(^bank_\d+_input$)");
  const regex regex_output(R"(^bank_\d+_output$)");
  for (const auto& arg : args_info) {
    if (regex_match(arg.name, regex_input)) ++bank_count_input;
    if (regex_match(arg.name, regex_output)) ++bank_count_output;
  }
#endif  // SODA_CPP_BINDING
  auto round_up = [](int64_t a, int64_t b) -> int64_t { return ((a - 1) / b + 1) * b; };

  // some run-time constants
  const int elem_count_per_cycle_input = burst_width / kWidth_input * bank_count_input;
  const int elem_count_per_cycle_output = burst_width / kWidth_output * bank_count_output;
  int32_t tile_count_dim_0 = (var_input_extent[0] - kStencilDim0 + 1 - 1) / (tile_size_0 - kStencilDim0 + 1) + 1;
  int64_t tile_count = tile_count_dim_0;

  // align each linearized tile to multiples of burst_width
  int64_t elem_count_per_tile = tile_size_0 * var_input_extent[1];
  int64_t cycle_count_per_tile = (elem_count_per_tile - 1) / elem_count_per_cycle_input + 1;
  int64_t elem_count_aligned_per_tile_i = cycle_count_per_tile * elem_count_per_cycle_input;
  int64_t elem_count_aligned_per_tile_o = cycle_count_per_tile * elem_count_per_cycle_output;

  // calculate size of each buffer
  int64_t buf_size_input = (tile_count * elem_count_aligned_per_tile_i + round_up(kStencilDistance, elem_count_per_cycle_input)) / bank_count_input * sizeof(Type_input);
  int64_t buf_size_output = (tile_count * elem_count_aligned_per_tile_o + round_up(kStencilDistance, elem_count_per_cycle_output)) / bank_count_output * sizeof(Type_output);

  // allocate memory for each buffer
  vector<unique_ptr<Type_input, decltype(&free)>> buf_input;
  buf_input.reserve(bank_count_input);
  for (int bank = 0; bank < bank_count_input; ++bank) {
    buf_input.emplace_back(static_cast<Type_input*>(aligned_alloc(4096, round_up(buf_size_input + (1 << 20), 4096))), &free);
  }
  vector<unique_ptr<Type_output, decltype(&free)>> buf_output;
  buf_output.reserve(bank_count_output);
  for (int bank = 0; bank < bank_count_output; ++bank) {
    buf_output.emplace_back(static_cast<Type_output*>(aligned_alloc(4096, round_up(buf_size_output + (1 << 20), 4096))), &free);
  }

  // tiling
  for(int32_t tile_index_dim_0 = 0; tile_index_dim_0 < tile_count_dim_0; ++tile_index_dim_0)
  {
    int32_t actual_tile_size_dim_0 = (tile_index_dim_0==tile_count_dim_0-1) ? var_input_extent[0] - (tile_size_0 - kStencilDim0 + 1) * tile_index_dim_0 : tile_size_0;
#pragma omp parallel for
    for(int32_t j = 0; j < var_input_extent[1]; ++j)
    {
      for(int32_t i = 0; i < actual_tile_size_dim_0; ++i)
      {
        // (x, y, z, w) is coordinates in tiled image
        // (p, q, r, s) is coordinates in original image
        // (i, j, k, l) is coordinates in a tile
        int32_t burst_index = (i + j * tile_size_0) / elem_count_per_cycle_input;
        int32_t burst_residue = (i + j * tile_size_0) % elem_count_per_cycle_input;
        int32_t p = tile_index_dim_0 * (tile_size_0 - kStencilDim0) + i;
        int32_t q = j;
        int64_t tiled_offset = (tile_index_dim_0) * elem_count_aligned_per_tile_i + burst_index * elem_count_per_cycle_input + burst_residue;
        int64_t original_offset = p * var_input_stride[0] + q * var_input_stride[1];
        buf_input[tiled_offset % bank_count_input].get()[tiled_offset / bank_count_input] = var_input_ptr[std::max(int64_t(0), original_offset - 0)];
      }
    }
  }

  clog << "INFO: tile_count[0] = " << tile_count_dim_0 << ", tile_size[0] = " << tile_size_0 << endl;
  clog << "INFO: input.extent[0] = " << var_input_extent[0] << ", input.extent[1] = " << var_input_extent[1] << "" << endl;
  clog << "INFO: input.stride[0] = " << var_input_stride[0] << ", input.stride[1] = " << var_input_stride[1] << "" << endl;
  clog << "INFO: input.min[0] = " << var_input_min[0] << ", input.min[1] = " << var_input_min[1] << "" << endl;
  clog << "INFO: output.extent[0] = " << var_output_extent[0] << ", output.extent[1] = " << var_output_extent[1] << "" << endl;
  clog << "INFO: output.stride[0] = " << var_output_stride[0] << ", output.stride[1] = " << var_output_stride[1] << "" << endl;
  clog << "INFO: output.min[0] = " << var_output_min[0] << ", output.min[1] = " << var_output_min[1] << "" << endl;

  int64_t tile_data_count = ((int64_t(var_input_extent[1]) * tile_size_0 - 1) / elem_count_per_cycle_input + 1) * elem_count_per_cycle_input / unroll_factor;
  int64_t cycle_count = ((int64_t(var_input_extent[1]) * tile_size_0 * tile_count_dim_0 + kStencilDistance - 1) / elem_count_per_cycle_input + 1);
  clog << "INFO: tile_data_count = " << tile_data_count << ", cycle_count = " << cycle_count << endl;

#ifdef SODA_CPP_BINDING
  ::erosion_kernel(
    (ap_uint<512>*)buf_output[0].get(), 
    (ap_uint<512>*)buf_input[0].get(), 
    cycle_count);

#else  // SODA_CPP_BINDING
  int arg_idx = 0;
  auto iter_input = buf_input.begin();
  auto iter_output = buf_output.begin();
  for (const auto& arg : args_info) {
    if (arg.name == "coalesced_data_num") {
      instance.SetArg(arg_idx, cycle_count);
      ++arg_idx;
    } else if (regex_match(arg.name, regex_input)) {
      auto buf = fpga::WriteOnly(iter_input->get(), buf_size_input / sizeof(Type_input));
      instance.AllocBuf(arg_idx, buf);
      instance.SetArg(arg_idx, buf);
      ++iter_input;
      ++arg_idx;
    } else if (regex_match(arg.name, regex_output)) {
      auto buf = fpga::ReadOnly(iter_output->get(), buf_size_output / sizeof(Type_output));
      instance.AllocBuf(arg_idx, buf);
      instance.SetArg(arg_idx, buf);
      ++iter_output;
      ++arg_idx;
    }
  }

  instance.WriteToDevice();
  instance.Exec();
  instance.ReadFromDevice();
  instance.Finish();

  clog << "Load throughput: " << std::setprecision(3) << instance.LoadThroughputGbps() << " GB/s" << endl;
  clog << "Compute latency: " << std::setprecision(3) << instance.ComputeTimeSeconds() << " s" << endl;
  clog << "Compute throughput (input): " << std::setprecision(3) << var_input_extent[0] * var_input_extent[1] / instance.ComputeTimeSeconds() * 1e-9 << " pixel/ns" << endl;
  clog << "Compute throughput (output): " << std::setprecision(3) << var_output_extent[0] * var_output_extent[1] / instance.ComputeTimeSeconds() * 1e-9 << " pixel/ns" << endl;
  clog << "Store throughput: " << std::setprecision(3) << instance.StoreThroughputGbps() <<" GB/s" << endl;
#endif  // SODA_CPP_BINDING

  for(int32_t tile_index_dim_0 = 0; tile_index_dim_0 < tile_count_dim_0; ++tile_index_dim_0)
  {
    int32_t actual_tile_size_dim_0 = (tile_index_dim_0 == tile_count_dim_0-1) ? var_input_extent[0] - (tile_size_0 - kStencilDim0 + 1) * tile_index_dim_0 : tile_size_0;
#pragma omp parallel for
    for(int32_t j = 9; j < var_output_extent[1] - 9; ++j)
    {
      for(int32_t i = 9; i < actual_tile_size_dim_0 - 9; ++i)
      {
        // (x, y, z, w) is coordinates in tiled image
        // (p, q, r, s) is coordinates in original image
        // (i, j, k, l) is coordinates in a tile
        int32_t p = tile_index_dim_0 * (tile_size_0-kStencilDim0 + 1) + i;
        int32_t q = j;
        int64_t original_offset = p * var_output_stride[0] + q * var_output_stride[1];
        int32_t burst_index_output = (i + j * tile_size_0 + 9225) / elem_count_per_cycle_output;
        int32_t burst_residue_output = (i + j * tile_size_0 + 9225) % elem_count_per_cycle_output;
        int64_t tiled_offset_output = (tile_index_dim_0) * elem_count_aligned_per_tile_o + burst_index_output * elem_count_per_cycle_output + burst_residue_output;
        var_output_ptr[original_offset] = buf_output[tiled_offset_output % bank_count_output].get()[tiled_offset_output / bank_count_output];
      }
    }
  }
  return 0;
}

} // namespace app
} // namespace soda

#ifdef SODA_TEST_MAIN

#include <ap_int.h>

int main(int argc, char *argv[])
{
  if (argc < 2 || argc > 4) {
    clog << "Usage: \n  " << argv[0] << " <xclbin> [input dimension 0] [input dimension 1]" << endl;
    return 2;
  }
  const char* xclbin = argv[1];
  int32_t dims[2] = {1024, soda::app::kStencilDim1 + 1};
  if (argc > 2) {
    dims[0] = std::max(dims[0], atoi(argv[2]));
  }
  if (argc > 3) {
    dims[1] = std::max(dims[1], atoi(argv[3]));
  }

  vector<int16_t> data_input(dims[0] * dims[1]);
  int32_t extent_input[2] = {dims[0], dims[1]};
  int32_t stride_input[2] = {1, dims[0]};
  int32_t min_input[2] = {0, 0};
  vector<int16_t> data_tmp(dims[0] * dims[1]);
  int32_t extent_tmp[2] = {dims[0], dims[1]};
  int32_t stride_tmp[2] = {1, dims[0]};
  int32_t min_tmp[2] = {0, 0};
  vector<int16_t> data_cr_var_0(dims[0] * dims[1]);
  int32_t extent_cr_var_0[2] = {dims[0], dims[1]};
  int32_t stride_cr_var_0[2] = {1, dims[0]};
  int32_t min_cr_var_0[2] = {0, 0};
  vector<int16_t> data_cr_var_1(dims[0] * dims[1]);
  int32_t extent_cr_var_1[2] = {dims[0], dims[1]};
  int32_t stride_cr_var_1[2] = {1, dims[0]};
  int32_t min_cr_var_1[2] = {0, 0};
  vector<int16_t> data_cr_var_2(dims[0] * dims[1]);
  int32_t extent_cr_var_2[2] = {dims[0], dims[1]};
  int32_t stride_cr_var_2[2] = {1, dims[0]};
  int32_t min_cr_var_2[2] = {0, 0};
  vector<int16_t> data_cr_var_3(dims[0] * dims[1]);
  int32_t extent_cr_var_3[2] = {dims[0], dims[1]};
  int32_t stride_cr_var_3[2] = {1, dims[0]};
  int32_t min_cr_var_3[2] = {0, 0};
  vector<int16_t> data_output(dims[0] * dims[1]);
  int32_t extent_output[2] = {dims[0], dims[1]};
  int32_t stride_output[2] = {1, dims[0]};
  int32_t min_output[2] = {0, 0};

  // initialization can be parallelized with -fopenmp
#pragma omp parallel for
  for(int32_t q = 0; q < dims[1]; ++q)
  {
    for(int32_t p = 0; p < dims[0]; ++p)
    {
      data_input[p * stride_input[0] + q * stride_input[1]] = p+q;
    }
  }

  soda::app::erosion(
    data_input.data(), 
    extent_input, 
    stride_input, 
    min_input, 
    data_output.data(), 
    extent_output, 
    stride_output, 
    min_output, 
    xclbin);

  int error_count = 0;

  // produce cr_var_0, can be parallelized with -fopenmp
#pragma omp parallel for
  for(int32_t q = 0; q < dims[1] - 10; ++q)
  {
    for(int32_t p = 0; p < dims[0] - 0; ++p)
    {
      // cr_var_0(0, 0) = min(input(0, 0), input(0, 10))
      data_cr_var_0[p*stride_cr_var_0[0]+q*stride_cr_var_0[1]] = std::min(data_input[(p+0)*stride_input[0] + (q+0)*stride_input[1]], data_input[(p+0)*stride_input[0] + (q+10)*stride_input[1]]);
    }
  }

  // produce cr_var_1, can be parallelized with -fopenmp
#pragma omp parallel for
  for(int32_t q = 0; q < dims[1] - 16; ++q)
  {
    for(int32_t p = 0; p < dims[0] - 0; ++p)
    {
      // cr_var_1(0, 0) = min(cr_var_0(0, 0), cr_var_0(0, 6), cr_var_0(0, 3))
      data_cr_var_1[p*stride_cr_var_1[0]+q*stride_cr_var_1[1]] = std::min(data_cr_var_0[(p+0)*stride_cr_var_0[0] + (q+0)*stride_cr_var_0[1]], std::min(data_cr_var_0[(p+0)*stride_cr_var_0[0] + (q+6)*stride_cr_var_0[1]], data_cr_var_0[(p+0)*stride_cr_var_0[0] + (q+3)*stride_cr_var_0[1]]));
    }
  }

  // produce tmp, can be parallelized with -fopenmp
#pragma omp parallel for
  for(int32_t q = 9; q < dims[1] - 9; ++q)
  {
    for(int32_t p = 0; p < dims[0] - 0; ++p)
    {
      // tmp(0, 9) = min(cr_var_1(0, 0), cr_var_1(0, 1), cr_var_1(0, 2), input(0, 9))
      data_tmp[p*stride_tmp[0]+q*stride_tmp[1]] = std::min(std::min(data_cr_var_1[(p+0)*stride_cr_var_1[0] + (q-9)*stride_cr_var_1[1]], data_cr_var_1[(p+0)*stride_cr_var_1[0] + (q-8)*stride_cr_var_1[1]]), std::min(data_cr_var_1[(p+0)*stride_cr_var_1[0] + (q-7)*stride_cr_var_1[1]], data_input[(p+0)*stride_input[0] + (q+0)*stride_input[1]]));
    }
  }

  // produce cr_var_2, can be parallelized with -fopenmp
#pragma omp parallel for
  for(int32_t q = 9; q < dims[1] - 9; ++q)
  {
    for(int32_t p = 0; p < dims[0] - 10; ++p)
    {
      // cr_var_2(0, 0) = min(tmp(0, 0), tmp(10, 0))
      data_cr_var_2[p*stride_cr_var_2[0]+q*stride_cr_var_2[1]] = std::min(data_tmp[(p+0)*stride_tmp[0] + (q+0)*stride_tmp[1]], data_tmp[(p+10)*stride_tmp[0] + (q+0)*stride_tmp[1]]);
    }
  }

  // produce cr_var_3, can be parallelized with -fopenmp
#pragma omp parallel for
  for(int32_t q = 9; q < dims[1] - 9; ++q)
  {
    for(int32_t p = 0; p < dims[0] - 16; ++p)
    {
      // cr_var_3(0, 0) = min(cr_var_2(0, 0), cr_var_2(6, 0), cr_var_2(3, 0))
      data_cr_var_3[p*stride_cr_var_3[0]+q*stride_cr_var_3[1]] = std::min(data_cr_var_2[(p+0)*stride_cr_var_2[0] + (q+0)*stride_cr_var_2[1]], std::min(data_cr_var_2[(p+6)*stride_cr_var_2[0] + (q+0)*stride_cr_var_2[1]], data_cr_var_2[(p+3)*stride_cr_var_2[0] + (q+0)*stride_cr_var_2[1]]));
    }
  }

  // produce output, can be parallelized with -fopenmp
#pragma omp parallel for
  for(int32_t q = 9; q < dims[1] - 9; ++q)
  {
    for(int32_t p = 9; p < dims[0] - 9; ++p)
    {
      // output(9, 0) = min(cr_var_3(0, 0), cr_var_3(1, 0), cr_var_3(2, 0), tmp(9, 0))
      int16_t result_output = std::min(std::min(data_cr_var_3[(p-9)*stride_cr_var_3[0] + (q+0)*stride_cr_var_3[1]], data_cr_var_3[(p-8)*stride_cr_var_3[0] + (q+0)*stride_cr_var_3[1]]), std::min(data_cr_var_3[(p-7)*stride_cr_var_3[0] + (q+0)*stride_cr_var_3[1]], data_tmp[(p+0)*stride_tmp[0] + (q+0)*stride_tmp[1]]));
      int16_t val_fpga = data_output[p * stride_output[0] + q * stride_output[1]];
      int16_t val_cpu = result_output;
      if (val_fpga != val_cpu) {
        if (error_count < 10) {
          fprintf(stderr, "%ld != %ld @(%d, %d)\n", int64_t(val_fpga), int64_t(val_cpu), p, q);
        }
        ++error_count;
      }
    }
  }

  clog << "INFO: " << (error_count ? "FAIL" : "PASS") << "!\n";

  return error_count ? 1 : 0;
}
#endif  // SODA_TEST_MAIN
