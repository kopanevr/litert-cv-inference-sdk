#include <gtest/gtest.h>

#include <memory>

#include "vision_core/segmentation_engine.hpp"

namespace vision::core {
namespace testing {
  TEST(SegmentationEngineFactoryTest, ReturnsNullptrWhenModelPathDoesNotExist) {
    auto engine = SegmentationEngine::Create(".tflite");
    EXPECT_EQ(engine, nullptr);
  }

  TEST(SegmentationEngineFactoryTest, ReturnsNullptrWhenPathIsEmpty) {
    auto engine = SegmentationEngine::Create("");
    EXPECT_EQ(engine, nullptr);
  }

  //
  class SegmentationEngineTest : public ::testing::Test {
    protected:
      static void SetUpTestSuite() {
        engine_ = SegmentationEngine::Create(TEST_DATA_DIR + "");
      }

      static void TearDownTestSuite() {
        //
      }

      inline static std::unique_ptr<SegmentationEngine> engine_;
  };

  TEST_F(SegmentationEngineTest, FailsOnNullImageData) {
    ImageView invalid_input{.data = nullptr};
    SegmentationMask output;

    EXPECT_FALSE(engine_->Process(invalid_input, output));
    EXPECT_TRUE(output.data.empty());
  }
}
}  // namespace vision::core
