cmake_minimum_required(VERSION 3.16)
project(maze_phase2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(maze_core
  core/src/Graph.cpp
  core/src/MazeGrid.cpp
  core/src/DisjointSet.cpp
  core/src/MazeGenerator.cpp
  core/src/MazeSolver.cpp
  core/src/Validation.cpp
  core/src/AsciiMaze.cpp
)
target_include_directories(maze_core PUBLIC core/include)

add_executable(maze_demo core/apps/main.cpp)
target_link_libraries(maze_demo PRIVATE maze_core)

enable_testing()
file(GLOB TEST_FILES CONFIGURE_DEPENDS "tests/test_*.cpp")
foreach(TEST_FILE IN LISTS TEST_FILES)
  get_filename_component(TEST_NAME "${TEST_FILE}" NAME_WE)
  add_executable("${TEST_NAME}" "${TEST_FILE}")
  target_link_libraries("${TEST_NAME}" PRIVATE maze_core)
  add_test(NAME "${TEST_NAME}" COMMAND "${TEST_NAME}")
endforeach()
