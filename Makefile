# Fichiers
OUT_OBJS_DIR = out/src
OUT_TESTS_OBJS_DIR = out/tests

MAIN_TARGET = main
MAIN = $(addsuffix .c, $(addprefix $(SRCS_DIR)/, $(MAIN_TARGET)))
MAIN_OBJS = $(addsuffix .o, $(addprefix $(OUT_OBJS_DIR)/, $(MAIN_TARGET)))

SRCS_DIR = src
SRCS_TARGETS = ia_1 fonts app_elem shader gl camera data_base map regles affichage ia_astar audio # Ajoutez vos fichiers sources ici !
SRCS = $(addsuffix .c, $(addprefix $(SRCS_DIR)/, $(SRCS_TARGETS)))
SRCS_OBJS = $(addsuffix .o, $(addprefix $(OUT_OBJS_DIR)/, $(SRCS_TARGETS)))

TESTS_DIR = tests
TESTS_TARGETS = test_data_base map_test test_audio test_ia  # Ajoutez vos fichiers tests ici !
TESTS = $(addsuffix .c, $(addprefix $(TESTS_DIR)/, $(TESTS_TARGETS)))
TESTS_OBJS = $(addsuffix .o, $(addprefix $(OUT_TESTS_OBJS_DIR)/, $(TESTS_TARGETS)))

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
# Inclusion du dossier include
CFLAGS += -I ./include/
LDFLAGS += -I ./include/
# Inclusion de la SDL et ses modules secondaires
CFLAGS  += $(shell pkg-config --cflags sdl2)
LDFLAGS += $(shell pkg-config --libs   sdl2)
CFLAGS  += $(shell pkg-config --cflags SDL2_image)
LDFLAGS += $(shell pkg-config --libs   SDL2_image)
CFLAGS  += $(shell pkg-config --cflags SDL2_mixer)
LDFLAGS += $(shell pkg-config --libs   SDL2_mixer)

# Inclusion de CGLM (OpenGL Mathematics for C)
CFLAGS += $(shell pkg-config --cflags cglm)
LDFLAGS += $(shell pkg-config --libs cglm)
# Inclusion de FreeType
CFLAGS  += $(shell pkg-config --cflags freetype2)
LDFLAGS += $(shell pkg-config --libs   freetype2)

# Par défaut
all: $(MAIN_TARGET) $(TESTS_TARGETS)

# Création des dossiers OUT de stockage des *.o
$(OUT_OBJS_DIR):
	mkdir -p $(OUT_OBJS_DIR)

$(OUT_TESTS_OBJS_DIR):
	mkdir -p $(OUT_TESTS_OBJS_DIR)

# Main
$(MAIN_TARGET): $(MAIN_OBJS) $(SRCS_OBJS)
	$(CC) $^ $(LDFLAGS) -o $@

# Linkage
$(TESTS_TARGETS): %: $(OUT_TESTS_OBJS_DIR)/%.o $(SRCS_OBJS) | $(OUT_TESTS_OBJS_DIR)
	$(CC) $^ $(LDFLAGS) -o $@

# Compilation - Object files
$(MAIN_OBJS): $(MAIN) | $(OUT_OBJS_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_OBJS_DIR)/%.o: $(SRCS_DIR)/%.c $(SRCS_DIR)/%.h | $(OUT_OBJS_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_TESTS_OBJS_DIR)/%.o: $(TESTS_DIR)/%.c | $(OUT_TESTS_OBJS_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Lancements
run: $(MAIN_TARGET)
	$(addprefix ./, $(MAIN_TARGET))

test: $(TESTS_TARGETS)
	$(addsuffix ;, $(addprefix ./, $(TESTS_TARGETS)))

# Résultat du 1er jalon - Laissez cette target toute seule pour le moment - NE PAS L'AJOUTER AU SRCS_TARGETS
terminal: src/terminal.c $(SRCS_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	./terminal

# Nettoyage
clean:
	rm -f $(MAIN_OBJS) $(MAIN_TARGET) $(SRCS_OBJS) $(TESTS_OBJS) $(TESTS_TARGETS)
	rm -f terminal test_audio
	rm -f *.exe
	rm -f *.dSYM

# PHONY
.PHONY: all run test clean
