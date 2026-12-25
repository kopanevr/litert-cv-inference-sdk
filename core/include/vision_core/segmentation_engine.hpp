#pragma once

#include <memory>
#include <string>

#include "types.hpp"

namespace vision::core {

class SegmentationEngine {
 public:
  static std::unique_ptr<SegmentationEngine> Create(const std::string& model_path);

  ~SegmentationEngine();

  SegmentationEngine(const SegmentationEngine&) = delete;
  SegmentationEngine& operator=(const SegmentationEngine&) = delete;

  SegmentationEngine(SegmentationEngine&&);
  SegmentationEngine& operator=(SegmentationEngine&&);

  bool Process(const ImageView& input, SegmentationMask& output);

 private:
  struct Impl;
  explicit SegmentationEngine(std::unique_ptr<Impl> impl);

  std::unique_ptr<Impl> impl_;
};

}  // namespace vision::core
