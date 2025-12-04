CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -lm

MAIN = main
TEST = test
OBJS = bisection.o

all: $(MAIN)

$(MAIN): $(OBJS) main.o
	$(CC) $(OBJS) main.o -o $(MAIN) $(CFLAGS)

$(TEST): $(OBJS) test.o
	$(CC) $(OBJS) test.o -o $(TEST) $(CFLAGS)

bisection.o: bisection.c bisection.h
	$(CC) -c bisection.c $(CFLAGS)

main.o: main.c bisection.h
	$(CC) -c main.c $(CFLAGS)

test.o: test.c bisection.h
	$(CC) -c test.c $(CFLAGS)

clean:
	rm -f *.o $(MAIN) $(TEST)
