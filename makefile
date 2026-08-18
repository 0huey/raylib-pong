INCLUDE = /usr/local/raylib/include
LIB = /usr/local/raylib/lib/libraylib.a
OPTIONS = -lGL -lm -lX11 -Wno-switch -Wall
SOURCES := $(wildcard *.c)

pong: $(SOURCES)
	gcc $^ $(LIB) -I$(INCLUDE) -o $@ $(OPTIONS)
