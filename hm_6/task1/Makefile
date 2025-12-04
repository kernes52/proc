# ==== Makefile (task1) ====
CC      = cc
CFLAGS  = -std=c11 -Wall -Wextra -O0
ASAN    = -fsanitize=address -fno-omit-frame-pointer

INCDIR  = include
SRCDIR  = src
TESTDIR = tests
BUILDDIR= build

TARGET  = test_list

SRC     = $(SRCDIR)/list.c
TESTSRC = $(TESTDIR)/test.c

OBJ     = $(BUILDDIR)/list.o $(BUILDDIR)/test.o

.PHONY: all run clean

all: $(TARGET)

# Линковка
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(ASAN) $^ -o $@

# Компиляция исходников в build/
$(BUILDDIR)/list.o: $(SRC) $(INCDIR)/list.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(ASAN) -I$(INCDIR) -c $< -o $@

$(BUILDDIR)/test.o: $(TESTSRC) $(INCDIR)/list.h | $(BUILDDIR)
	$(CC) $(CFLAGS) $(ASAN) -I$(INCDIR) -c $< -o $@

# Создать папку build при необходимости
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILDDIR) $(TARGET)
