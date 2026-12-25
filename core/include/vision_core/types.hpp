#pragma once

#include <cstdint>
#include <vector>

namespace vision::core {

struct ImageView {
  const uint8_t* data = nullptr;
  int width = 0;
  int height = 0;
  int channels = 0;
};

template <typename T>
struct TensorView {
  const T* data = nullptr;
  int width = 0;
  int height = 0;
  int channels = 0;

  //
  size_t size() const {
    return static_cast<size_t>(width) * static_cast<size_t>(height) *
           static_cast<size_t>(channels);
  }
};

struct SegmentationMask {
  std::vector<uint8_t> data;
  int width = 0;
  int height = 0;
};

}  // namespace vision::core