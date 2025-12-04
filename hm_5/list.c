#include "list.h"
#include <stdio.h>
#include <string.h>

#define MAX_CAPACITY 100

static void* g_list[MAX_CAPACITY];
static list_data_type g_types[MAX_CAPACITY];
static size_t g_size = 0;

void** create_list(void) {
    g_size = 0;
    return g_list;
}

int append_list(void** list, void* item, list_data_type type) {
    if (g_size >= MAX_CAPACITY) {
        return -1;
    }
    
    *(list + g_size) = item;
    *(g_types + g_size) = type;
    g_size++;
    
    return 0;
}

void print_list(void** list) {
    printf("List size = %zu\n", g_size);
    
    for (size_t i = 0; i < g_size; i++) {
        void* item = *(list + i);
        list_data_type type = *(g_types + i);
        
        switch (type) {
            case int_type:
                printf("%d ", *((int*)item));
                break;
            case float_type:
                printf("%f ", *((float*)item));
                break;
            case string_type:
                printf("%s ", (char*)item);
                break;
        }
    }
    printf("\n");
}

size_t get_list_size(void** list) {
    return g_size;
}

size_t get_list_capacity(void) {
    return MAX_CAPACITY;
}