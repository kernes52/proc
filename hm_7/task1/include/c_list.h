#ifndef C_LIST_H
#define C_LIST_H

#include <stddef.h>

// Типи даних які підтримує список
typedef enum {
    int_type,
    float_type,
    string_type
} list_data_type;

// Оголошення структури (вперед)
typedef struct c_list c_list;

// Структура списку з function pointers
struct c_list {
    void **data;           // масив покажчиків на дані
    list_data_type *types; // масив типів
    size_t size;           // поточний розмір
    size_t capacity;       // виділена пам'ять

    // Function pointers для методів
    int (*append)(c_list *list, void *item, list_data_type type);
    int (*pop)(c_list *list);
    void (*print)(const c_list *list);
    size_t (*get_size)(const c_list *list);
    size_t (*get_capacity)(const c_list *list);
    void (*free_list)(c_list *list);
    
    // Варіант 3: remove_item та sort
    void (*remove_item)(c_list *list, void *item, list_data_type type);
    void (*sort)(c_list *list);
};

// Створення списку
c_list* create_list(size_t initial_capacity);

// Робота з файлами (Task 2)
c_list* create_list_from_file(const char *filename);
int dump_list_to_file(const c_list *list, const char *filename);

#endif