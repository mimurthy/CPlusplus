cmake_minimum_required(VERSION 3.14)
project(SmartPtrs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SmartPtrs src/main.cpp)
target_include_directories(SmartPtrs PRIVATE include)

# ---- Tests (GoogleTest) ----
include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(shared_ptr_tests tests/shared_ptr_test.cpp)
target_include_directories(shared_ptr_tests PRIVATE include)
target_link_libraries(shared_ptr_tests PRIVATE GTest::gtest_main)

# Catch leaks, double-deletes and UB while testing.
option(SANITIZE "Build tests with ASan/UBSan" ON)
if(SANITIZE)
  target_compile_options(shared_ptr_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(shared_ptr_tests PRIVATE -fsanitize=address,undefined)
endif()

include(GoogleTest)
gtest_discover_tests(shared_ptr_tests)

# ---- unique_ptr tests ----
add_executable(unique_ptr_tests tests/unique_ptr_test.cpp)
target_include_directories(unique_ptr_tests PRIVATE include)
target_link_libraries(unique_ptr_tests PRIVATE GTest::gtest_main)
if(SANITIZE)
  target_compile_options(unique_ptr_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(unique_ptr_tests PRIVATE -fsanitize=address,undefined)
endif()
gtest_discover_tests(unique_ptr_tests)
