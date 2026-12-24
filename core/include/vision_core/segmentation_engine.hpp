#pragma once

#include <memory>
#include <string>

#include "types.hpp"

namespace vision::core {

class SegmentationEngine {
 public:
  explicit SegmentationEngine(const std::string& model_path);
  ~SegmentationEngine();

  SegmentationEngine(const SegmentationEngine&) = delete;
  SegmentationEngine& operator=(const SegmentationEngine&) = delete;

  SegmentationEngine(SegmentationEngine&&) = default;
  SegmentationEngine& operator=(SegmentationEngine&&) = default;

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace vision::core
