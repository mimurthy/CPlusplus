cmake_minimum_required(VERSION 3.14)
project(Templates)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# One small executable per topic.
foreach(name basics tuple_demo enable_if_demo sfinae_demo concepts_demo)
  add_executable(${name} src/${name}.cpp)
  target_compile_options(${name} PRIVATE -Wall -Wextra)
  target_include_directories(${name} PRIVATE include)
endforeach()
