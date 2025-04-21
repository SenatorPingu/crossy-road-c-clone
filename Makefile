CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = test_data_base map_test regles
SRC = test_data_base.c data_base.c map.c regles.c
OBJS = $(SRC:.c=.o)
LIBS = -lsqlite3

all: test_data_base map_test regles

test: test_data_base map_test
	./test_data_base
	./map_test
	./regles

test_data_base: test_data_base.c data_base.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

<<<<<<< HEAD
map_test: map_test.c map.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
=======
%.o: %.c 
>>>>>>> feature/data_base
	$(CC) $(CFLAGS) -c $< -o $@

regles: regles.o map.o
	$(CC) $(CFLAGS) -o $@ $^

terminal: terminal.c data_base.o map.o regles.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS) -lncurses
	./terminal

clean:
<<<<<<< HEAD
	rm $(OBJS)
	rm $(TARGET)
	rm *.o
	rm *.exe
=======
	rm -f test_data_base test.db
	rm -rf *.dSYM
	rm -rf *.o
	rm -rf *.o

test: test_data_base
	./test_data_base
>>>>>>> feature/data_base

.PHONY: all clean run
