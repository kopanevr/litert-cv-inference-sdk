cmake_minimum_required(VERSION 3.20)
project(cv_inference_core VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# add_subdirectory(${CMAKE_SOURCE_DIR}/core)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/core/include/version.hpp.in"
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/core/include/version.hpp"
    @ONLY
)
