#include "postprocessor.hpp"

namespace vision::core::pipeline {

//
bool Postprocess(const TensorView<const float>& output,
                 std::vector<SegmentationMask>& out_mask) {
  return true;
}

}  // namespace vision::core::pipeline
