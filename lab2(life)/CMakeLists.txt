cmake_minimum_required(VERSION 4.2)
project(lab2_life_)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXE_LINKER_FLAGS "-static")

add_executable(lab2_life_ main.cpp
        fileparser.cpp
        gamesets.cpp
        consoleview.cpp
        game.cpp
        args.cpp
        args.h)