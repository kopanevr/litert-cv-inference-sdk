#pragma once

//

#include <string>

//

#include "types.hpp"

//

namespace vision::core {

class SegmentationEngine {
 public:
  explicit SegmentationEngine(const std::string& model_path);

 private:
  std::string model_path_;
};

}  // namespace vision::core
