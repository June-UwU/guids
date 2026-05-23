cmake_minimum_required(VERSION 3.12)
project(guid VERSION 1.0)

enable_testing()
add_subdirectory(tests)

file(GLOB_RECURSE SRC_FILES "src/*.cxx")

add_library(guid ${SRC_FILES})

target_include_directories(guid PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(guid PUBLIC cxx_std_20)

