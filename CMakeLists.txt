cmake_minimum_required(VERSION 3.12)
project(dbt_recon_project LANGUAGES CXX)

# Use modern C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable warnings (optional but recommended)
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Root include directories
include_directories(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/core
    ${PROJECT_SOURCE_DIR}/geometry
    ${PROJECT_SOURCE_DIR}/operator
    ${PROJECT_SOURCE_DIR}/phantom
    ${PROJECT_SOURCE_DIR}/detector
    ${PROJECT_SOURCE_DIR}/io
)

# Collect all source files recursively
file(GLOB_RECURSE SOURCES
    "${PROJECT_SOURCE_DIR}/core/*.cpp"
    "${PROJECT_SOURCE_DIR}/geometry/*.cpp"
    "${PROJECT_SOURCE_DIR}/operator/*.cpp"
    "${PROJECT_SOURCE_DIR}/phantom/*.cpp"
    "${PROJECT_SOURCE_DIR}/detector/*.cpp"
    "${PROJECT_SOURCE_DIR}/io/*.cpp"
    "${PROJECT_SOURCE_DIR}/main.cpp"
)

# Build executable
add_executable(dbt_recon ${SOURCES})
