# ==== Makefile (task2) ====
CC      = cc
CFLAGS  = -std=c11 -Wall -Wextra -O0
ASAN    = -fsanitize=address -fno-omit-frame-pointer

INCDIR  = include
SRCDIR  = src
TESTDIR = tests
BUILDDIR= build

TARGET  = test_getline

# !!! ИСПОЛЬЗУЕМ ТВОИ ФАЙЛЫ getline.c и getline.h
SRC     = $(SRCDIR)/getline.c
TESTSRC = $(TESTDIR)/test.c

OBJ     = $(BUILDDIR)/getline.o $(BUILDDIR)/test.o

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(ASAN) $^ -o $@

$(BUILDDIR)/getline.o: $(SRC) $(INCDIR)/getline.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(ASAN) -I$(INCDIR) -c $< -o $@

$(BUILDDIR)/test.o: $(TESTSRC) $(INCDIR)/getline.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(ASAN) -I$(INCDIR) -c $< -o $@

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILDDIR) $(TARGET)
