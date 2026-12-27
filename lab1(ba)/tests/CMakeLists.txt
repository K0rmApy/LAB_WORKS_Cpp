include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(bitarray_tests BitArrayTest.cpp)
target_link_libraries(bitarray_tests bitarray GTest::gtest_main)

if(NOT MSVC AND NOT MINGW)
    target_compile_options(bitarray PUBLIC -fsanitize=address,undefined -fno-sanitize-recover=all -g)
    target_link_options(bitarray PUBLIC -fsanitize=address,undefined)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(bitarray PRIVATE --coverage)
    target_link_options(bitarray PUBLIC --coverage)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(bitarray PRIVATE -fprofile-instr-generate -fcoverage-mapping)
    target_link_options(bitarray PUBLIC -fprofile-instr-generate)
endif()

add_test(NAME bitarray_tests COMMAND bitarray_tests)
