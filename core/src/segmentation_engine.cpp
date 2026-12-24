#include "vision_core/segmentation_engine.hpp"

namespace vision::core {

struct Impl {
  explicit Impl(const std::string& model_path) {

  }
};

SegmentationEngine::SegmentationEngine(const std::string& model_path)
    : impl_(std::make_unique<Impl>(model_path)) {}

SegmentationEngine::~SegmentationEngine() = default;

}  // namespace vision::core
