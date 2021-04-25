cmake_minimum_required(VERSION 3.10)
project(aft-game2)

include_directories(
    /usr/local/include/SDL2
    /usr/local/include/SDL2/SDL2
    /usr/local/include/SDL2_ttf
    include
    include/state
)

add_executable(
    aft-game2
    src/jsoncpp.cpp
    src/textentity/canvas.cpp
    src/textentity/input.cpp
    src/textentity/label.cpp
    src/state/start_screen_state.cpp
    src/state/engine_state.cpp
    src/state/difficulty_screen_state.cpp
    src/state/game_screen_state.cpp
    src/state/paused_game_screen_state.cpp
    src/state/game_over_screen_state.cpp
    src/state/context.cpp
    src/state/state.cpp
    src/state/state_changer.cpp
    src/game.cpp
    src/block.cpp
    src/record.cpp
    src/main.cpp
)

set_property(TARGET aft-game2 PROPERTY CXX_STANDARD 17)

find_library(SDL_LIB SDL2 PATHS /usr/local/lib/SDL2 REQUIRED)
find_library(SDL_TTF_LIB SDL2_ttf PATHS /usr/local/lib/SDL2_ttf REQUIRED)
target_link_libraries(aft-game2 ${SDL_LIB} ${SDL_TTF_LIB})
