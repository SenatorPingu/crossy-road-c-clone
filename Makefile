# Fichiers
SRCS_DIR = src
SRCS_TARGETS = data_base map regles main # Ajoutez vos fichiers sources ici !
SRCS = $(addprefix $(SRCS_DIR)/, $(TARGETS))
SRCS_OBJS = $(SRCS:.c=.o)

TESTS_DIR = tests
TESTS_TARGETS = test_data_base map_test # Ajoutez vos fichiers tests ici !
TESTS = $(addprefix $(TESTS_DIR)/, $(TESTS_TARGETS))
TESTS_OBJS = $(TESTS:.c=o)

# Compilation
CC = gcc
CFLAGS = -std=gnu11 -Wall -Wextra -pedantic -O3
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

test: $(TESTS)
	./test_data_base
	./map_test
	./regles

openGL: openGL.o

# Résultat du 1er jalon - Laissez seul le terminal
terminal: terminal.c data_base.o map.o regles.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS) -lncurses
	./terminal

clean:
	rm -f $(SRCS_OBJS) $(SRCS_TARGETS) $(TESTS_OBJS) $(TESTS_TARGETS)
	rm -f terminal
	rm -f *.exe

.PHONY: all clean run
