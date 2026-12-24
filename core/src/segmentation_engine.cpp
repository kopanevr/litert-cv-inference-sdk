#include "vision_core/segmentation_engine.hpp"

namespace vision::core {

SegmentationEngine::SegmentationEngine(const std::string& model_path)
    : model_path_(model_path) {}

SegmentationEngine::~SegmentationEngine() = default;

}  // namespace vision::core
