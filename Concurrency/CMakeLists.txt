cmake_minimum_required(VERSION 3.14)
project(Concurrency)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(concurrency src/main.cpp)
target_include_directories(concurrency PRIVATE include)
target_compile_options(concurrency PRIVATE -Wall -Wextra)
target_link_libraries(concurrency PRIVATE Threads::Threads)
