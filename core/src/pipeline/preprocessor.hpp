#pragma once

#include "vision_core/types.hpp"

namespace vision::core::pipeline {

bool Preprocess(const ImageView& input, float* dst_tensor);

}  // namespace vision::core::pipeline
