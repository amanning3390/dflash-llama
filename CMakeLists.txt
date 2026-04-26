cmake_minimum_required(VERSION 3.20)

project(dflash-llama
    VERSION 0.0.1
    DESCRIPTION "DFlash speculative decoding for llama.cpp and GGUF"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(DFLASH_BUILD_TOOLS "Build dflash-llama command line tools" ON)
option(DFLASH_PATCH_LLAMA "Apply local llama.cpp patches at configure time" OFF)

add_library(dflash_llama INTERFACE)
target_include_directories(dflash_llama INTERFACE include)

if(DFLASH_BUILD_TOOLS)
    message(STATUS "dflash-llama tools are not implemented yet")
endif()

