cmake_minimum_required(VERSION 3.16)

project(McPc)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(McPc
  src/mcpc.cpp src/compiler.cpp src/vm.cpp
)
