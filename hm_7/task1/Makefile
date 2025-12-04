CC = clang
CXX = clang++
CFLAGS = -Wall -Wextra -g -I./include
CXXFLAGS = -Wall -Wextra -g -std=c++17 -I./include

# gtest (homebrew на Mac M4)
GTEST_DIR = /opt/homebrew/opt/googletest
GTEST_INCLUDE = -I$(GTEST_DIR)/include
GTEST_LIB = -L$(GTEST_DIR)/lib -lgtest -lgtest_main -pthread

# Папки
SRC_DIR = src
INC_DIR = include
TEST_DIR = tests
BUILD_DIR = build

# Файли
SRC = $(SRC_DIR)/c_list.c
OBJ = $(BUILD_DIR)/c_list.o
TEST_SRC = $(TEST_DIR)/test.c
TEST_OBJ = $(BUILD_DIR)/test.o
TEST_BIN = $(BUILD_DIR)/test_runner

all: $(BUILD_DIR) $(OBJ)

# Створити папку build
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Компіляція c_list.c
$(OBJ): $(SRC) $(INC_DIR)/c_list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)

# Компіляція та лінковка тестів
$(TEST_BIN): $(TEST_SRC) $(OBJ) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(GTEST_INCLUDE) $(TEST_SRC) $(OBJ) $(GTEST_LIB) -o $(TEST_BIN)

# Запуск тестів
test: $(TEST_BIN)
	./$(TEST_BIN)

# Перевірка пам'яті (macOS)
leaks: $(TEST_BIN)
	leaks --atExit -- ./$(TEST_BIN)

# Очищення
clean:
	rm -rf $(BUILD_DIR)
	rm -f *.txt

.PHONY: all test leaks clean