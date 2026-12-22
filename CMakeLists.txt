cmake_minimum_required(VERSION 3.16)
project(snake_game CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SNAKE_WERROR "Treat compiler warnings as errors" OFF)
if(MSVC)
  add_compile_options(/W4)
  if(SNAKE_WERROR)
    add_compile_options(/WX)
  endif()
else()
  add_compile_options(-Wall -Wextra)
  if(SNAKE_WERROR)
    add_compile_options(-Werror)
  endif()
endif()

# Game rules and text rendering. No console calls in here.
add_library(snake_core src/snake.cpp)
target_include_directories(snake_core PUBLIC src)

enable_testing()
add_executable(snake_tests tests/test_snake.cpp)
target_link_libraries(snake_tests PRIVATE snake_core)
add_test(NAME snake_tests COMMAND snake_tests)

# The playable game uses the Windows console.
if(WIN32)
  add_executable(snake src/main.cpp)
  target_link_libraries(snake PRIVATE snake_core)
endif()
