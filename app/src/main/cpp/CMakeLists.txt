cmake_minimum_required(VERSION 3.22.1)
project(aetraid CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(aetraid SHARED
    aetraid.cpp
    esp.cpp
    hook.cpp)

target_compile_options(aetraid PRIVATE -O2 -fvisibility=hidden -Wall)
target_link_libraries(aetraid android log dl)

option(USE_DOBBY "Use Dobby for hooks" OFF)
if(USE_DOBBY)
    target_compile_definitions(aetraid PRIVATE USE_DOBBY)
    target_include_directories(aetraid PRIVATE ${CMAKE_SOURCE_DIR}/dobby)
    target_link_libraries(aetraid PRIVATE ${CMAKE_SOURCE_DIR}/dobby/arm64-v8a/libdobby.a)
endif()
