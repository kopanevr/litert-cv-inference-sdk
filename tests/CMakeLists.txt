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

include(GoogleTest)
gtest_discover_tests(cv_core_test)
