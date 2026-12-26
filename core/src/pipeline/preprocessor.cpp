#include "preprocessor.hpp"

#include <opencv2/imgproc.hpp>

namespace vision::core::pipeline {

//
bool Preprocess(const ImageView& input, TensorView<float>& output) {
  if (!input.data || input.height <= 0 || input.width <= 0 ||
      input.channels != 3) {
    return false;
  }
  if (!output.data || output.height <= 0 || output.width <= 0 ||
      output.channels != 3) {
    return false;
  }
  return true;
}

}  // namespace vision::core::pipeline
