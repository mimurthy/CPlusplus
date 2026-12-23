cmake_minimum_required(VERSION 3.14)
project(Callables)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(lambdas src/main.cpp)
target_compile_options(lambdas PRIVATE -Wall -Wextra)
target_include_directories(lambdas PRIVATE include)
target_link_libraries(lambdas PRIVATE Threads::Threads)

# ---- Tests (GoogleTest) ----
include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Catch memory errors and UB while testing.
option(SANITIZE "Build tests with ASan/UBSan" ON)

include(GoogleTest)

# One test executable per topic: tests/<name>_test.cpp
foreach(t lambda function_pointer functor std_function bind invoke comparison)
  add_executable(${t}_tests tests/${t}_test.cpp)
  target_compile_options(${t}_tests PRIVATE -Wall -Wextra)
  target_include_directories(${t}_tests PRIVATE include)
  target_link_libraries(${t}_tests PRIVATE GTest::gtest_main Threads::Threads)
  if(SANITIZE)
    target_compile_options(${t}_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(${t}_tests PRIVATE -fsanitize=address,undefined)
  endif()
  gtest_discover_tests(${t}_tests)
endforeach()
