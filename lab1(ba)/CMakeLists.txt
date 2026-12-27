cmake_minimum_required(VERSION 3.14)
project(BitArray CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(bitarray BitArray.cpp)
target_include_directories(bitarray PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(bitarray_app main.cpp)
target_link_libraries(bitarray_app bitarray)

enable_testing()
add_subdirectory(tests)
