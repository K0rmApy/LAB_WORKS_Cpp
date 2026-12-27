cmake_minimum_required(VERSION 3.14)
project(sound_processor CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sound_processor
        src/main.cpp
        src/wav/wav_reader.cpp
        src/wav/wav_writer.cpp
        src/converters/converters.cpp
        src/converters/factory.cpp
        src/pipeline/config_parser.cpp
        src/pipeline/processor.cpp)

target_include_directories(sound_processor PRIVATE src)
