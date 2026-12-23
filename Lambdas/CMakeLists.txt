cmake_minimum_required(VERSION 3.14)
project(Lambdas)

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
add_executable(lambda_tests tests/lambda_test.cpp)
target_compile_options(lambda_tests PRIVATE -Wall -Wextra)
target_include_directories(lambda_tests PRIVATE include)
target_link_libraries(lambda_tests PRIVATE GTest::gtest_main Threads::Threads)

# Catch memory errors and UB while testing.
option(SANITIZE "Build tests with ASan/UBSan" ON)
if(SANITIZE)
  target_compile_options(lambda_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(lambda_tests PRIVATE -fsanitize=address,undefined)
endif()

include(GoogleTest)
gtest_discover_tests(lambda_tests)
