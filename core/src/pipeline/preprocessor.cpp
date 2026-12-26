#include "preprocessor.hpp"

#include <opencv2/imgproc.hpp>

namespace vision::core::pipeline {

//
bool Preprocess(const ImageView& input, TensorView<float>& output) {
  if (!input.data || input.height <= 0 || input.width <= 0 ||
      input.channels != 3) {
    return false;
  }
  if (input.stride != 0 && input.stride < input.width * input.channels) {
    return false;
  }
  if (!output.data || output.height <= 0 || output.width <= 0 ||
      output.channels != 3) {
    return false;
  }

  const size_t step = (input.stride > 0) ? static_cast<size_t>(input.stride)
                                         : cv::Mat::AUTO_STEP;

  const cv::Mat src_mat(input.height, input.height, CV_8UC3,
                        const_cast<uint8_t*>(input.data), step);

  return true;
}

}  // namespace vision::core::pipeline
