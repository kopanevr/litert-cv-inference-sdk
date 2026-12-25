#pragma once

#include <cstdint>

namespace vision::core {

struct ImageView {
  const uint8_t* data = nullptr;
  int width = 0;
  int height = 0;
  int channels = 0;
};

struct SegmentationMask {
  int width = 0;
  int height = 0;

};

}  // namespace vision::core