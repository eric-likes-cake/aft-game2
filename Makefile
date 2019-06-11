CPP         := g++
CPPFLAGS    := -Wall -Wextra -g -fmax-errors=3 $(shell sdl2-config --cflags)
INCLUDES    := -I./include
LIBRARYS    := -lncursesw $(shell sdl2-config --libs) -lSDL2_ttf
OBJECTS     := obj/canvas.o \
               obj/label.o \
               obj/menu.o \
               obj/input.o \
               obj/start_screen_state.o \
               obj/difficulty_screen_state.o \
               obj/game_screen_state.o \
               obj/paused_game_screen_state.o \
               obj/game_over_screen_state.o \
               obj/context.o \
               obj/state.o \
               obj/game.o \
               obj/block.o \
               obj/record.o \
               obj/main.o
PROGRAM     := aft-game2

vpath %.cpp src src/state src/textentity

$(PROGRAM): $(OBJECTS)
	$(CPP) $(CPPFLAGS) $(INCLUDES) $(OBJECTS) -o $(PROGRAM) $(LIBRARYS)

obj/%.o: %.cpp
	$(CPP) $(CPPFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -vf $(PROGRAM) $(OBJECTS)
