cmake_minimum_required(VERSION 3.10)
project(aft-game2)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/sdl2")

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(jsoncpp REQUIRED)

get_target_property(JSON_INC_PATH jsoncpp_lib INTERFACE_INCLUDE_DIRECTORIES)

include_directories(
    include
    include/state
    ${JSON_INC_PATH}
)

add_executable(
    aft-game2
    WIN32
    src/textentity/canvas.cpp
    src/textentity/input.cpp
    src/textentity/label.cpp
    src/textentity/menu.cpp
    src/state/start_screen_state.cpp
    src/state/engine_state.cpp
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

target_link_libraries(aft-game2 SDL2::Main)
target_link_libraries(aft-game2 SDL2::TTF)
target_link_libraries(aft-game2 jsoncpp_lib)
