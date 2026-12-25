#pragma once

#include "vision_core/types.hpp"

namespace vision::core::pipeline {

bool Preprocess(const ImageView& input, TensorView<float>& output);

}  // namespace vision::core::pipeline
