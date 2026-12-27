#include <gtest/gtest.h>

#include "vision_core/segmentation_engine.hpp"

namespace vision::core {
namespace testing {
  TEST(SegmentationEngineTest, ReturnsNullptrWhenPathIsEmpty) {
    auto engine = SegmentationEngine::Create("");
    EXPECT_EQ(engine, nullptr);
  }
}
}  // namespace vision::core
