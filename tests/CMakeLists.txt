set(TEST_ASSETS_OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/assets")
set(SEGMENTATION_MODEL_NAME "selfie_multiclass_256x256.tflite")

configure_file(
  "${CMAKE_SOURCE_DIR}/models/${SEGMENTATION_MODEL_NAME}"
  "${CMAKE_CURRENT_SOURCE_DIR}/assets/${SEGMENTATION_MODEL_NAME}"
  COPYONLY)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0)

FetchContent_MakeAvailable(googletest)

add_executable(cv_core_test
  segmentation_test.cpp)

target_link_libraries(cv_core_test
  PRIVATE
    cv_inference_core
    GTest::gtest_main)

target_compile_definitions(cv_core_test
  PRIVATE
    TEST_DATA_DIR="${TEST_ASSETS_OUT_DIR}"
    SEGMENTATION_MODEL_NAME="${SEGMENTATION_MODEL_NAME}")

include(GoogleTest)
gtest_discover_tests(cv_core_test)
