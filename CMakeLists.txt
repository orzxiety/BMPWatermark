cmake_minimum_required(VERSION 3.24)

project(BMPWatermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(BMPWatermark_lib STATIC
    lib/file_io.cpp
    lib/watermark.cpp
)

target_include_directories(BMPWatermark_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

add_executable(
    BMPWatermark
    bin/main.cpp
)

target_link_libraries(BMPWatermark PRIVATE BMPWatermark_lib)

# Тесты
enable_testing()

add_executable(watermark_test lib/watermark_test.cpp)
target_link_libraries(watermark_test PRIVATE BMPWatermark_lib)
add_test(NAME watermark_test COMMAND watermark_test)