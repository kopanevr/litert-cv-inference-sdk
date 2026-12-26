include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
)

FetchContent_MakeAvailable(googletest)

add_executable(cv_core_test
  segmentation_test.cpp)

target_link_libraries(cv_core_test
  PRIVATE
    cv_inference_core
    GTest::gtest_main)
