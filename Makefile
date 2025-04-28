# Fichiers
TEST_TARGET = test_data_base
TARGET = map_test regles
SRCS = map_test.c data_base.c map.c regles.c
OBJS = $(SRCS:.c=.o)

# Compilation
CC = gcc
CFLAGS = -std=gnu11 -Wall -pedantic -O3
# Dans le fichier fourni par M. Bouthier
##CC = clang
##CFLAGS = -std=gnu11 -Wall -pedantic -O3
# Ce qu'on avait mis :
## -Wall -Wextra -std=c11 -g

# Debug
CFLAGS  += -g
CFLAGS  += -fsanitize=address -fno-omit-frame-pointer
LDFLAGS += -fsanitize=address

# Libs
LIBS = -lsqlite3
CFLAGS  += $(shell pkg-config --cflags sdl2)
LDFLAGS += $(shell pkg-config --libs   sdl2)
CFLAGS  += $(shell pkg-config --cflags SDL2_image)
LDFLAGS += $(shell pkg-config --libs   SDL2_image)
# CFLAGS  += $(shell pkg-config --cflags sdl2_gfx)
# LDFLAGS += $(shell pkg-config --libs   sdl2_gfx)
# CFLAGS  += $(shell pkg-config --cflags sdl2_mixer)
# LDFLAGS += $(shell pkg-config --libs   sdl2_mixer)
# CFLAGS  += $(shell pkg-config --cflags sdl2_ttf)
# LDFLAGS += $(shell pkg-config --libs   sdl2_ttf)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ $(LDFLAGS) -o $@ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(LIBS)

run: main
	./main

test: test_data_base map_test
	./test_data_base
	./map_test
	./regles

openGL: openGL.o

terminal: terminal.c data_base.o map.o regles.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS) -lncurses
	./terminal

clean:
	rm -f $(OBJS) $(TARGET)
	rm -f terminal
	rm -f *.exe *.o

.PHONY: all clean run
