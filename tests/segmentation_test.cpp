#include <gtest/gtest.h>

#include <filesystem>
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
    const auto model_path = std::filesystem::path(TEST_DATA_DIR) /
                            std::filesystem::path(SEGMENTATION_MODEL_NAME);

    std::error_code ec;
    ASSERT_TRUE(std::filesystem::exists(model_path, ec))
        << "\nError: " << ec.message();
    ASSERT_TRUE(std::filesystem::is_regular_file(model_path, ec))
        << "\nError: " << ec.message();

    engine_ = SegmentationEngine::Create(model_path.string());
    ASSERT_NE(engine_, nullptr);
  }

  static void TearDownTestSuite() {
    //
  }

  inline static std::unique_ptr<SegmentationEngine> engine_;
};

TEST_F(SegmentationEngineTest, FailsOnInvalidArguments) {
  constexpr int kValidDimension = 256;
  uint8_t dummy_pixel = 0;
  SegmentationMask output;

  // 1.
  ImageView invalid_input{.data = nullptr, .height = kValidDimension, .width = kValidDimension};
  EXPECT_FALSE(engine_->Process(invalid_input, output));
  EXPECT_TRUE(output.data.empty());

  // 2.
  ImageView invalid_height_width{.data = &dummy_pixel, .height = 0, .width = 0};
  EXPECT_FALSE(engine_->Process(invalid_height_width, output));
  EXPECT_TRUE(output.data.empty());

  // 3.
  ImageView invalid_height{.data = &dummy_pixel, .height = 0, .width = kValidDimension};
  EXPECT_FALSE(engine_->Process(invalid_height, output));
  EXPECT_TRUE(output.data.empty());

  // 4.
  ImageView invalid_width{.data = &dummy_pixel, .height = kValidDimension, .width = 0};
  EXPECT_FALSE(engine_->Process(invalid_width, output));
  EXPECT_TRUE(output.data.empty());
}

class PreprocessTest : public ::testing::Test {};

}  // namespace testing
}  // namespace vision::core
