cmake_minimum_required(VERSION 3.13)
project(PongUndTetris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_library(Engine STATIC Engine.cpp)
target_include_directories(Engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(Engine PUBLIC SDL3::SDL3 PRIVATE OpenGL::GL)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
add_subdirectory(Tetris games/Tetris)
add_subdirectory(Pong games/Pong)
