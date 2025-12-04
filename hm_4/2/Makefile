# Компілятор та флаги
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
LDFLAGS = 

# Вихідні файли
SOURCES = array_utils.c
HEADERS = array_utils.h
OBJECTS = $(SOURCES:.c=.o)

# Виконувані файли
MAIN_EXEC = main_task2
TEST_EXEC = test_array_utils

# Основна ціль - збирає все
all: $(MAIN_EXEC) $(TEST_EXEC)

# Основна програма
$(MAIN_EXEC): main_task2.o $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Тестова програма
$(TEST_EXEC): test_array_utils.o $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Компіляція об'єктних файлів
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Запуск основної програми
run: $(MAIN_EXEC)
	./$(MAIN_EXEC)

# Запуск тестів
test: $(TEST_EXEC)
	./$(TEST_EXEC)

# Очищення скомпільованих файлів
clean:
	rm -f $(OBJECTS) main_task2.o test_array_utils.o $(MAIN_EXEC) $(TEST_EXEC)

# Повне перезбирання
rebuild: clean all

# Допомога
help:
	@echo "Доступні команди:"
	@echo "  make          - Компілює всі програми"
	@echo "  make all      - Те саме що make"
	@echo "  make run      - Компілює і запускає основну програму"
	@echo "  make test     - Компілює і запускає тести"
	@echo "  make clean    - Видаляє всі скомпільовані файли"
	@echo "  make rebuild  - Повне перезбирання (clean + all)"
	@echo "  make help     - Показує цю довідку"

# Фіктивні цілі (не файли)
.PHONY: all run test clean rebuild help