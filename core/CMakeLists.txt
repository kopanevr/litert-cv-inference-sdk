SET(LITERT_CC_SDK_DIR "${CMAKE_SOURCE_DIR}/third_party/litert_cc_sdk")
SET(LITERT_SDK_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/litert_cc_sdk")

find_package(OpenCV REQUIRED COMPONENTS core imgproc)

add_subdirectory("${LITERT_CC_SDK_DIR}" "${LITERT_SDK_BUILD_DIR}")

add_library(cv_inference_core SHARED
  src/pipeline/preprocessor.cpp
  src/pipeline/postprocessor.cpp
  src/segmentation_engine.cpp)

target_include_directories(cv_inference_core
  PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${LITERT_CC_SDK_DIR}"
    "${LITERT_SDK_BUILD_DIR}"
    "${CMAKE_BINARY_DIR}/include")

target_link_libraries(cv_inference_core
  PRIVATE
    litert_cc_api
    opencv_core
    opencv_imgproc)
