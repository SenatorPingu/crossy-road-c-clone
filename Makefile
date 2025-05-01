# Fichiers
SRCS_DIR = src
SRCS_TARGETS = data_base map regles main # Ajoutez vos fichiers sources ici !
SRCS = $(addprefix $(SRCS_DIR)/, $(TARGETS))
SRCS_OBJS = $(addsuffix .o, $(SRCS_TARGETS))

TESTS_DIR = tests
TESTS_TARGETS = test_data_base map_test # Ajoutez vos fichiers tests ici !
TESTS = $(addprefix $(TESTS_DIR)/, $(TESTS_TARGETS))
TESTS_OBJS = $(addsuffix .o, $(TESTS_TARGETS))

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

all: $(SRCS_TARGETS) #$(TESTS_TARGETS)

$(SRCS_TARGETS): $(SRCS)

$(SRCS): $(SRCS_OBJS)
	$(CC) $^ $(LDFLAGS) -o $@ $(LIBS)

$(TESTS): $(TESTS_OBJS)
	$(CC) $^ $(LDFLAGS) -o $@ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

	

run: main
	./main

test: $(TESTS)
	$(addprefix ./, $(TESTS_TARGETS))

#openGL: openGL.o

# Résultat du 1er jalon - Laissez cette target toute seule pour le moment - NE PAS L'AJOUTER AU SRCS_TARGETS
terminal: terminal.c data_base.o map.o regles.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS) -lncurses
	./terminal

clean:
	rm -f $(SRCS_OBJS) $(SRCS_TARGETS) $(TESTS_OBJS) $(TESTS_TARGETS)
	rm -f terminal
	rm -f *.exe

.PHONY: all run test clean
