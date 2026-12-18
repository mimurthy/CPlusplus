cmake_minimum_required(VERSION 3.14)
project(Containers)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Containers src/main.cpp)
target_include_directories(Containers PRIVATE include)

# ---- Tests (GoogleTest) ----
include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(vector_tests tests/vector_test.cpp)
target_include_directories(vector_tests PRIVATE include)
target_link_libraries(vector_tests PRIVATE GTest::gtest_main)

# Catch leaks, double-deletes and UB while testing.
option(SANITIZE "Build tests with ASan/UBSan" ON)
if(SANITIZE)
  target_compile_options(vector_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(vector_tests PRIVATE -fsanitize=address,undefined)
endif()

include(GoogleTest)
gtest_discover_tests(vector_tests)
