RAYLIB = /usr/local/raylib
INCLUDE = $(RAYLIB)/include
LIB = $(RAYLIB)/lib/libraylib.a
OPTIONS = -lGL -lm -lX11 -Wno-switch -Wall
SOURCES := $(wildcard src/*.c)

pong: $(SOURCES)
	gcc $^ $(LIB) -I$(INCLUDE) -o $@ $(OPTIONS)
