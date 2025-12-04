#include "list.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    // Створюємо два списки і перевіряємо властивості 
    List *A = create_list();
    List *B = create_list();
    assert(A != NULL && B != NULL);
    assert(get_list_size(A) == 0);
    assert(get_list_capacity(A) == 0);

    //Додаємо різні типи у список 
    int i1 = 5;
    float f1 = 3.14f;
    char *s1 = "hello";
    assert(append_list(A, &i1, int_type) == 0);
    assert(append_list(A, &f1, float_type) == 0);
    assert(append_list(A, s1, string_type) == 0);
    assert(get_list_size(A) == 3);

    printf("Список A:\n");
    print_list(A);

    // Додаємо у список 
    int i2 = 10;
    char *s2 = "world";
    assert(append_list(B, &i2, int_type) == 0);
    assert(append_list(B, s2, string_type) == 0);
    printf("Список B:\n");
    print_list(B);

    // Видаляємо останній елемент зі списку 
    assert(pop_list(A) == 0);
    printf("Видалено останній елемент зі списку A\n");
    printf("Список A після pop:\n");
    print_list(A);

    free_list(A);
    free_list(B);

    printf("Усі тести для списку пройдені успішно\n");
    return 0;
}
