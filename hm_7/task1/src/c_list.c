#include "c_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Прототипи внутрішніх функцій
static int list_append(c_list *list, void *item, list_data_type type);
static int list_pop(c_list *list);
static void list_print(const c_list *list);
static size_t list_get_size(const c_list *list);
static size_t list_get_capacity(const c_list *list);
static void list_free(c_list *list);
static void list_remove_item(c_list *list, void *item, list_data_type type);
static void list_sort(c_list *list);

// Допоміжна функція - перевірка чи є місце
static int ensure_capacity(c_list *list, size_t need) {
    if (need <= list->capacity) return 0;
    
    size_t new_cap = list->capacity ? list->capacity : 2;
    while (new_cap < need) new_cap *= 2;
    
    void **new_data = realloc(list->data, new_cap * sizeof(void*));
    if (!new_data) return -1;
    
    list_data_type *new_types = realloc(list->types, new_cap * sizeof(list_data_type));
    if (!new_types) {
        list->data = new_data;
        return -1;
    }
    
    list->data = new_data;
    list->types = new_types;
    list->capacity = new_cap;
    return 0;
}

// Допоміжна - зменшення пам'яті якщо список майже пустий
static void maybe_shrink(c_list *list) {
    if (list->capacity >= 4 && list->size * 4 <= list->capacity) {
        size_t new_cap = list->capacity / 2;
        void **new_data = realloc(list->data, new_cap * sizeof(void*));
        if (!new_data) return;
        
        list_data_type *new_types = realloc(list->types, new_cap * sizeof(list_data_type));
        if (!new_types) return;
        
        list->data = new_data;
        list->types = new_types;
        list->capacity = new_cap;
    }
}

// Створення списку
c_list* create_list(size_t initial_capacity) {
    c_list *list = malloc(sizeof(c_list));
    if (!list) return NULL;
    
    list->data = NULL;
    list->types = NULL;
    list->size = 0;
    list->capacity = 0;
    
    // Якщо задано початкову ємність
    if (initial_capacity > 0) {
        list->data = malloc(initial_capacity * sizeof(void*));
        list->types = malloc(initial_capacity * sizeof(list_data_type));
        if (!list->data || !list->types) {
            free(list->data);
            free(list->types);
            free(list);
            return NULL;
        }
        list->capacity = initial_capacity;
    }
    
    // Присвоюємо function pointers
    list->append = list_append;
    list->pop = list_pop;
    list->print = list_print;
    list->get_size = list_get_size;
    list->get_capacity = list_get_capacity;
    list->free_list = list_free;
    list->remove_item = list_remove_item;
    list->sort = list_sort;
    
    return list;
}

// Додати елемент в кінець
static int list_append(c_list *list, void *item, list_data_type type) {
    if (!list) return -1;
    if (ensure_capacity(list, list->size + 1) != 0) return -1;
    
    list->data[list->size] = item;
    list->types[list->size] = type;
    list->size++;
    return 0;
}

// Видалити останній елемент
static int list_pop(c_list *list) {
    if (!list || list->size == 0) return -1;
    list->size--;
    maybe_shrink(list);
    return 0;
}

// Вивести список
static void list_print(const c_list *list) {
    if (!list) return;
    
    printf("[");
    for (size_t i = 0; i < list->size; i++) {
        if (i > 0) printf(", ");
        
        switch (list->types[i]) {
            case int_type:
                printf("%d", *(int*)list->data[i]);
                break;
            case float_type:
                printf("%.2f", *(float*)list->data[i]);
                break;
            case string_type:
                printf("\"%s\"", (char*)list->data[i]);
                break;
        }
    }
    printf("]\n");
}

// Отримати розмір
static size_t list_get_size(const c_list *list) {
    return list ? list->size : 0;
}

// Отримати ємність
static size_t list_get_capacity(const c_list *list) {
    return list ? list->capacity : 0;
}

// Звільнити пам'ять
static void list_free(c_list *list) {
    if (!list) return;
    free(list->data);
    free(list->types);
    free(list);
}

// Варіант 3: Видалити елемент за значенням
static void list_remove_item(c_list *list, void *item, list_data_type type) {
    if (!list || list->size == 0) return;
    
    // Шукаємо елемент
    size_t found = list->size;
    for (size_t i = 0; i < list->size; i++) {
        if (list->types[i] != type) continue;
        
        int match = 0;
        switch (type) {
            case int_type:
                match = (*(int*)list->data[i] == *(int*)item);
                break;
            case float_type:
                match = (*(float*)list->data[i] == *(float*)item);
                break;
            case string_type:
                match = (strcmp((char*)list->data[i], (char*)item) == 0);
                break;
        }
        
        if (match) {
            found = i;
            break;
        }
    }
    
    // Якщо знайшли - видаляємо
    if (found < list->size) {
        for (size_t i = found; i < list->size - 1; i++) {
            list->data[i] = list->data[i + 1];
            list->types[i] = list->types[i + 1];
        }
        list->size--;
        maybe_shrink(list);
    }
}

// Допоміжна для порівняння при сортуванні
static int compare_elements(void *a, list_data_type type_a, void *b, list_data_type type_b) {
    if (type_a != type_b) {
        return (int)type_a - (int)type_b;
    }
    
    switch (type_a) {
        case int_type:
            return *(int*)a - *(int*)b;
        case float_type: {
            float fa = *(float*)a;
            float fb = *(float*)b;
            if (fa < fb) return -1;
            if (fa > fb) return 1;
            return 0;
        }
        case string_type:
            return strcmp((char*)a, (char*)b);
    }
    return 0;
}

// Варіант 3: Сортування (bubble sort)
static void list_sort(c_list *list) {
    if (!list || list->size < 2) return;
    
    for (size_t i = 0; i < list->size - 1; i++) {
        for (size_t j = 0; j < list->size - i - 1; j++) {
            if (compare_elements(list->data[j], list->types[j],
                                list->data[j+1], list->types[j+1]) > 0) {
                void *tmp_data = list->data[j];
                list->data[j] = list->data[j + 1];
                list->data[j + 1] = tmp_data;
                
                list_data_type tmp_type = list->types[j];
                list->types[j] = list->types[j + 1];
                list->types[j + 1] = tmp_type;
            }
        }
    }
}

// Task 2: Створити список з файлу
c_list* create_list_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return NULL;
    
    c_list *list = create_list(2);
    if (!list) {
        fclose(file);
        return NULL;
    }
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;
        
        // Формат: i:123, f:3.14, s:hello
        if (strlen(line) < 3 || line[1] != ':') continue;
        
        char type_char = line[0];
        char *value_str = line + 2;
        
        if (type_char == 'i') {
            int *val = malloc(sizeof(int));
            if (val) {
                *val = atoi(value_str);
                list->append(list, val, int_type);
            }
        }
        else if (type_char == 'f') {
            float *val = malloc(sizeof(float));
            if (val) {
                *val = atof(value_str);
                list->append(list, val, float_type);
            }
        }
        else if (type_char == 's') {
            char *val = malloc(strlen(value_str) + 1);
            if (val) {
                strcpy(val, value_str);
                list->append(list, val, string_type);
            }
        }
    }
    
    fclose(file);
    return list;
}

// Task 2: Зберегти список у файл
int dump_list_to_file(const c_list *list, const char *filename) {
    if (!list || !filename) return -1;
    
    FILE *file = fopen(filename, "w");
    if (!file) return -1;
    
    for (size_t i = 0; i < list->size; i++) {
        switch (list->types[i]) {
            case int_type:
                fprintf(file, "i:%d\n", *(int*)list->data[i]);
                break;
            case float_type:
                fprintf(file, "f:%f\n", *(float*)list->data[i]);
                break;
            case string_type:
                fprintf(file, "s:%s\n", (char*)list->data[i]);
                break;
        }
    }
    
    fclose(file);
    return 0;
}