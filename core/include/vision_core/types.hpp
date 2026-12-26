#pragma once

#include <cstdint>
#include <vector>

namespace vision::core {

struct ImageView {
  const uint8_t* data = nullptr;
  int height = 0;
  int width = 0;
  int channels = 0;
  int stride = 0;
};

template <typename T>
struct TensorView {
  T* data = nullptr;
  int height = 0;
  int width = 0;
  int channels = 0;

  //
  size_t size() const {
    if (height <= 0 || width <= 0 || channels <= 0) return 0;
    return static_cast<size_t>(width) * static_cast<size_t>(height) *
           static_cast<size_t>(channels);
  }
};

struct SegmentationMask {
  std::vector<uint8_t> data;
  int height = 0;
  int width = 0;
};

}  // namespace vision::core