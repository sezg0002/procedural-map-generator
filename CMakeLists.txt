
cmake_minimum_required(VERSION 3.15)
project(ProceduralMapGenerator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(pmg
    src/main.cpp
)

# Enable more warnings when using GCC/Clang
if (CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(pmg PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
elseif (MSVC)
    target_compile_options(pmg PRIVATE /W4 /permissive-)
endif()

target_include_directories(pmg PRIVATE src)
