#include "list.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

void test_create_list() {
    void** list = create_list();
    assert(list != NULL);
    assert(get_list_size(list) == 0);
    printf("✓ test_create_list passed\n");
}

void test_get_capacity() {
    size_t capacity = get_list_capacity();
    assert(capacity == 100);
    printf("✓ test_get_capacity passed\n");
}

void test_append_int() {
    void** list = create_list();
    int a = 42;
    
    int result = append_list(list, &a, int_type);
    assert(result == 0);
    assert(get_list_size(list) == 1);
    printf("✓ test_append_int passed\n");
}

void test_append_float() {
    void** list = create_list();
    float f = 3.14f;
    
    int result = append_list(list, &f, float_type);
    assert(result == 0);
    assert(get_list_size(list) == 1);
    printf("✓ test_append_float passed\n");
}

void test_append_string() {
    void** list = create_list();
    char* str = "hello";
    
    int result = append_list(list, str, string_type);
    assert(result == 0);
    assert(get_list_size(list) == 1);
    printf("✓ test_append_string passed\n");
}

void test_append_multiple() {
    void** list = create_list();
    int a = 5;
    float b = 3.14f;
    char* c = "world";
    
    append_list(list, &a, int_type);
    append_list(list, &b, float_type);
    append_list(list, c, string_type);
    
    assert(get_list_size(list) == 3);
    printf("✓ test_append_multiple passed\n");
}

void test_list_size_tracking() {
    void** list = create_list();
    assert(get_list_size(list) == 0);
    
    int vals[5] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) {
        append_list(list, &vals[i], int_type);
        assert(get_list_size(list) == (size_t)(i + 1));
    }
    printf("✓ test_list_size_tracking passed\n");
}

void test_print_list() {
    void** list = create_list();
    int a = 5;
    float b = 3.14f;
    char* c = "hello";
    
    append_list(list, &a, int_type);
    append_list(list, &b, float_type);
    append_list(list, c, string_type);
    
    printf("Testing print_list:\n");
    print_list(list);
    printf("✓ test_print_list passed\n");
}

void run_all_tests() {
    printf("Running List Unit Tests...\n\n");
    
    test_create_list();
    test_get_capacity();
    test_append_int();
    test_append_float();
    test_append_string();
    test_append_multiple();
    test_list_size_tracking();
    test_print_list();
    
    printf("\n✓ All tests passed!\n");
}

int main() {
    run_all_tests();
    return 0;
}