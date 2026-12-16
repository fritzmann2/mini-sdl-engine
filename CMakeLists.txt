cmake_minimum_required(VERSION 3.13)
project(PongUndTetris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_library(Engine STATIC Engine.cpp)
target_include_directories(Engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(Engine PUBLIC SDL3::SDL3 PRIVATE OpenGL::GL)

add_executable(Tetris Tetris/Tetris.cpp)
target_link_libraries(Tetris PRIVATE Engine)

add_executable(Pong Pong/pong2.cpp)
target_link_libraries(Pong PRIVATE Engine)
