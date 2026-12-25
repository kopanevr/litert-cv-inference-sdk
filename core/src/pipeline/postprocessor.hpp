#pragma once

#include <vector>

#include "vision_core/types.hpp"

namespace vision::core::pipeline {

//
bool Postprocess(const TensorView<const float>& output,
                 std::vector<SegmentationMask>& out_mask);

}  // namespace vision::core::pipeline
