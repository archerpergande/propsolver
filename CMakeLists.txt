cmake_minimum_required(VERSION 3.16)
project(propsolver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#
# COMPILATION
#

file(GLOB_RECURSE CPP_SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE C_SOURCES "${CMAKE_SOURCE_DIR}/src/*.c")

set(SOURCES ${CPP_SOURCES} ${C_SOURCES})
add_executable(propsolver ${SOURCES})