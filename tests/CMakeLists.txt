add_executable(cv_core_test
  segmentation_test.cpp)

target_link_libraries(cv_core_test
  PRIVATE
    cv_inference_core)
