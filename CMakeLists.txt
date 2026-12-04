# It was created with the 4.4.4
cmake_minimum_required(VERSION 3.23)

project(FootyCLI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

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

# Link dependencies
target_link_libraries(FootyLibrary PUBLIC CURL::libcurl)

# Test executable
add_executable(FootyTest tests/main.cpp)
target_link_libraries(FootyTest PRIVATE FootyLibrary)

# Link library
target_link_libraries(FootyCLI PRIVATE FootyLibrary)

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

