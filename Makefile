CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = test_data_base
SRC = test_data_base.c data_base.c
OBJS = $(SRC:.c=.o)
LIBS = -lsqlite3

all: test_data_base

test: test_data_base map_test
	./test_data_base
	./map_test

test_data_base: test_data_base.c data_base.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

map_test: map_test.c map.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f test_data_base test.db
	rm -f *.o
	rm -rf *.dSYM
	rm -f map_test

.PHONY: all clean run

