CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic
TARGETS = main test_list

.PHONY: all clean test

all: $(TARGETS)

main: main.o list.o array_utils.o
	$(CC) $(CFLAGS) -o main main.o list.o array_utils.o

test_list: test_list.o list.o
	$(CC) $(CFLAGS) -o test_list test_list.o list.o

main.o: main.c list.h array_utils.h
	$(CC) $(CFLAGS) -c main.c

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

array_utils.o: array_utils.c array_utils.h
	$(CC) $(CFLAGS) -c array_utils.c

test_list.o: test_list.c list.h
	$(CC) $(CFLAGS) -c test_list.c

test: test_list
	./test_list

clean:
	rm -f *.o $(TARGETS)

run: main
	./main