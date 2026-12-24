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
  ~SegmentationEngine();

  SegmentationEngine(const SegmentationEngine&) = delete;
  SegmentationEngine& operator=(const SegmentationEngine&) = delete;

  SegmentationEngine(const SegmentationEngine&&) = delete;
  SegmentationEngine& operator=(const SegmentationEngine&&) = delete;

 private:
  std::string model_path_;
};

}  // namespace vision::core
