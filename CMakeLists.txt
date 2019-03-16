cmake_minimum_required(VERSION 3.10)
project(tetris-clone2)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/sdl2")

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

include_directories(
    include
    include/state
)

add_executable(
    tetris-clone2
    WIN32
    src/state/start_screen_state.cpp
    src/state/difficulty_screen_state.cpp
    src/state/game_screen_state.cpp
    src/state/paused_game_screen_state.cpp
    src/state/game_over_screen_state.cpp
    src/state/context.cpp
    src/state/state.cpp
    src/game.cpp
    src/block.cpp
    src/record.cpp
    src/main.cpp
)

target_link_libraries(tetris-clone2 SDL2::Main)
target_link_libraries(tetris-clone2 SDL2::TTF)
