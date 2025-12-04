#include "list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const size_t INITIAL_CAP = 2;  //Стартова вместимость

static int ensure_capacity(List *lst, size_t need_size) { //перевірка чи є місце для того щоб додати новий елемент 
    if (need_size <= lst->capacity) return 0;
    size_t new_cap = lst->capacity ? lst->capacity : INITIAL_CAP;
    while (new_cap < need_size) new_cap *= 2;

    void **new_data = realloc(lst->data, new_cap * sizeof(void*));
    if (!new_data) return -1;

    value_type *new_types = realloc(lst->types, new_cap * sizeof(value_type));
    if (!new_types) { //збільшуемо масив поінтерів під елементи
        void **rollback = realloc(new_data, lst->capacity * sizeof(void*)); //відкочуємо перший realloc назад (rollback)
        (void)rollback; 
        return -1;
    }

    lst->data = new_data;
    lst->types = new_types;
    lst->capacity = new_cap;
    return 0;
}

static void maybe_shrink(List *lst) { // якщо список на 1/2 пустий зменшуємо память 
    if (lst->capacity >= 4 && lst->size * 4 <= lst->capacity) {
        size_t new_cap = lst->capacity / 2;
        void **new_data = realloc(lst->data, new_cap * sizeof(void*));
        if (!new_data) return; 
        value_type *new_types = realloc(lst->types, new_cap * sizeof(value_type));
        if (!new_types) {
            void **rollback = realloc(new_data, lst->capacity * sizeof(void*));
            (void)rollback;
            return;
        }
        lst->data = new_data;
        lst->types = new_types;
        lst->capacity = new_cap;
    }
}

List* create_list(void) {
    List *lst = malloc(sizeof(List));
    if (!lst) return NULL;
    lst->data = NULL; //Ініціалізуємо всі поля нулями
    lst->types = NULL;
    lst->size = 0;
    lst->capacity = 0;
    return lst;
}

size_t get_list_size(const List *lst) {
    return lst ? lst->size : 0;
}

size_t get_list_capacity(const List *lst) {
    return lst ? lst->capacity : 0;
}

int append_list(List *lst, void *value, value_type t) { //додаєм елемент в кінець списку
    if (!lst) return -1;
    if (ensure_capacity(lst, lst->size + 1) != 0) return -1;
    lst->data[lst->size] = value; 
    lst->types[lst->size] = t;
    lst->size += 1;
    return 0;
}

int pop_list(List *lst) { // видаляємо ласт елемент
    if (!lst || lst->size == 0) return -1;
    lst->size -= 1;
    maybe_shrink(lst);
    return 0;
}

void free_list(List *lst) {
    if (!lst) return;
    free(lst->data); // Звільняємо масив покажчиків
    free(lst->types); //масив типів
    free(lst); //саму структуру
}

void print_list(const List *lst) {
    if (!lst) return;
    printf("Розмір списку = %zu\n", lst->size);
    for (size_t i = 0; i < lst->size; i++) {
        switch (lst->types[i]) {
            case int_type:
                printf("%d ", *(int*)lst->data[i]);
                break;
            case float_type:
                printf("%f ", *(float*)lst->data[i]);
                break;
            case string_type:
                printf("%s ", (char*)lst->data[i]);
                break;
            default:
                printf("<невідомо> ");
        }
    }
    printf("\n");
    printf("Розмір: %zu, місткість: %zu\n", lst->size, lst->capacity);
}
