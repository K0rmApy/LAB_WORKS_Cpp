cmake_minimum_required(VERSION 4.2)
project(lab0b)

set(CMAKE_CXX_STANDARD 20)

add_executable(lab0b main.cpp
)
if (WIN32)
    target_link_options(lab0b PRIVATE -static -static-libgcc -static-libstdc++)
endif()
