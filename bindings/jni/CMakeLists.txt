add_library(cv_inference_jni SHARED
  src/segmentation_jni.cpp)

target_link_libraries(cv_inference_jni
  PRIVATE
    cv_inference_core)
