#include "postprocessor.hpp"

namespace vision::core::pipeline {

//
bool Postprocess(const TensorView<const float>& output,
                 SegmentationMask& mask) {
  if (!output.data || output.height <= 0 || output.width <= 0 ||
      output.channels <= 0 || output.channels > 256) {
    return false;
  }

  const int num_pixels = output.height * output.width;

  mask.height = output.height;
  mask.width = output.width;
  mask.data.resize(num_pixels);

  const float* pixel_ptr = output.data;
  for (int i = 0; i < num_pixels; ++i) {
    int best_channel = 0;
    float max_val = pixel_ptr[0];

    for (int c = 1; c < output.channels; ++c) {
      if (pixel_ptr[c] > max_val) {
        max_val = pixel_ptr[c];
        best_channel = c;
      }
    }
    mask.data[i] = static_cast<uint8_t>(best_channel);
    pixel_ptr += output.channels;
  }

  return true;
}

}  // namespace vision::core::pipeline
