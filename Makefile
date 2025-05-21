# Fichiers
MAIN_TARGET = main
MAIN = $(addsuffix .c, $(addprefix $(SRCS_DIR)/, $(MAIN_TARGET)))
MAIN_OBJS = $(MAIN:.c=.o)

SRCS_DIR = src
SRCS_TARGETS = fonts app_elem shader gl camera data_base map regles affichage
SRCS = $(addsuffix .c, $(addprefix $(SRCS_DIR)/, $(SRCS_TARGETS)))
SRCS_OBJS = $(SRCS:.c=.o)

TESTS_DIR = tests
TESTS_TARGETS = test_data_base map_test # Ajoutez vos fichiers tests ici !
TESTS = $(addsuffix .c, $(addprefix $(TESTS_DIR)/, $(TESTS_TARGETS)))
TESTS_OBJS = $(TESTS:.c=.o)

# Compilation
CC = gcc
CFLAGS = -std=gnu11 -Wall -Wextra -pedantic -O3

# Debug
CFLAGS  += -g
CFLAGS  += -fsanitize=address -fno-omit-frame-pointer
LDFLAGS += -fsanitize=address

# Libs
LIBS = -lsqlite3 -lncurses -lm
CFLAGS += $(LIBS)
LDFLAGS += $(LIBS)
CFLAGS  += $(shell pkg-config --cflags sdl2)
LDFLAGS += $(shell pkg-config --libs   sdl2)
CFLAGS  += $(shell pkg-config --cflags SDL2_image)
LDFLAGS += $(shell pkg-config --libs   SDL2_image)
# Pour inclure CGLM - (GL Mathematics for C)
CFLAGS += -I./thirdparty/
# Inclusion de FreeType
CFLAGS  += $(shell pkg-config --cflags freetype2)
LDFLAGS += $(shell pkg-config --libs   freetype2)

# Par défaut
all: $(MAIN_TARGET) $(TESTS_TARGETS)

# Main
$(MAIN_TARGET): $(MAIN_OBJS) $(SRCS_OBJS)
	$(CC) $^ $(LDFLAGS) -o $@

# Linkage
$(TESTS_TARGETS): %: $(TESTS_DIR)/%.o $(SRCS_OBJS)
	$(CC) $^ $(LDFLAGS) -o $@

# Compilation - Object files
$(SRCS_DIR)/%.o: $(SRCS_DIR)/%.c $(SRCS_DIR)/%.h
	$(CC) $(CFLAGS) -c $< -o $@

$(TESTS_DIR)/%.o: $(TESTS_DIR)/%.c $(TESTS_DIR)/%.h
	$(CC) $(CFLAGS) -c $< -o $@

# Lancements
run: $(MAIN_TARGET)
	$(addprefix ./, $(MAIN_TARGET))

test: $(TESTS_TARGETS)
	$(addsuffix ;, $(addprefix ./, $(TESTS_TARGETS)))

# Résultat du 1er jalon - Laissez cette target toute seule pour le moment - NE PAS L'AJOUTER AU SRCS_TARGETS
terminal: src/terminal.c $(SRCS_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS) -lncurses -lm
	./terminal

ia: src/ia_1.c $(SRCS_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS) $(LDFLAGS) -lncurses
	./ia

# Nettoyage
clean:
	rm -f $(MAIN_OBJS) $(MAIN_TARGET) $(SRCS_OBJS) $(SRCS_TARGETS) $(TESTS_OBJS) $(TESTS_TARGETS)
	rm -f terminal ia
	rm -f *.exe
	rm -f *.dSYM

# PHONY
.PHONY: all run test clean
