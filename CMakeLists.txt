cmake_minimum_required(VERSION 3.20.0)
project(ArUcoCam VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enable Qt features
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4 /WX)
    add_compile_options(/wd4996 /wd4244)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
    add_compile_options(-Wno-unused-variable -Wno-unused-parameter)
endif()

# Define DEBUG_MODE for debug builds
add_compile_definitions(
    $<$<CONFIG:Debug>:DEBUG_MODE>
)

# Find required packages
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)


add_subdirectory(src)

# Unit tests
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  enable_testing()
  add_subdirectory(tests)
endif()
