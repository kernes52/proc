#ifndef LIST_H
#define LIST_H

#include <stddef.h>

typedef enum {
    int_type,
    float_type,
    string_type
} value_type;

// Внутрішня структура списку //
typedef struct {
    void   **data;      // динамічний масив вказівників на елементи 
    value_type *types;  // масив типів для виведення або тестування 
    size_t size;        // кількість елементів 
    size_t capacity;    // вміщується без realoc
} List;

// Публічний інтерфейс (API)//
List*  create_list(void);
size_t get_list_size(const List *lst);
size_t get_list_capacity(const List *lst);
int    append_list(List *lst, void *value, value_type t);
int    pop_list(List *lst);         // видалити останній елемент 
void   free_list(List *lst);        // звільнити усю динамічну пам’ять 
void   print_list(const List *lst); // допоміжний вивід списку 

#endif
