# It was created with the 4.4.4
cmake_minimum_required(VERSION 3.23) 

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


project(FootyCLI)
add_executable(FootyCLI src/main.cpp)

# Library setup
add_library(FootyLibrary)

target_sources(FootyLibrary
  PRIVATE
    src/league.cpp
    src/menu.cpp

  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      include
    FILES
      include/league.hpp
      include/menu.hpp
)

# Test executable
add_executable(FootyTest tests/main.cpp)
target_link_libraries(FootyTest PRIVATE FootyLibrary)

# Compilation
target_compile_options(FootyCLI PRIVATE
    -ggdb
    -O0
    -pedantic-errors
    -Wall
    -Weffc++
    -Wextra
    -Wconversion
    -Wsign-conversion
)

target_link_libraries(FootyCLI PRIVATE FootyLibrary)
