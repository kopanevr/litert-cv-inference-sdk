#pragma once

#include <vector>

#include "vision_core/types.hpp"

namespace vision::core::pipeline {

//
bool Postprocess(const TensorView<const float>& output,
                 SegmentationMask& mask);

}  // namespace vision::core::pipeline
