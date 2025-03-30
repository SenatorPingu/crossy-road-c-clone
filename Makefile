CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = test_data_base
SRC = test_data_base.c data_base.c
OBJS = $(SRC:.c=.o)
LIBS = -lsqlite3

all: test_data_base

test_data_base: test_data_base.c data_base.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f test_data_base test.db
	rm -rf *.dSYM
	rm -rf *.o

test: test_data_base
	./test_data_base

.PHONY: all clean run
