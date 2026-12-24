SET(LITERT_CC_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/litert_cc_sdk")

add_library(cv_inference_core SHARED src/main.cpp)

target_include_directories(cv_inference_core PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${LITERT_CC_SDK_DIR}/include"
)

find_library(LITERT_LIB
    NAMES LiteRt
    PATHS "${LITERT_CC_SDK_DIR}"
    NO_DEFAULT_PATH # Искать строго в указанной папке, игнорируя системные каталоги (/usr/lib и др.)
    REQUIRED
)

target_link_libraries(cv_inference_core PRIVATE
    "${LITERT_LIB}"
)
