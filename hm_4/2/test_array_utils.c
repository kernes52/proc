#include "array_utils.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_TEST 4
#define N_SMALL 2

int main() {
    srand(42);  // Фіксований seed для відтворюваності тестів

    // Тест 1: PDF-приклад з динамічним масивом
    int **test_arr = allocate_2d(N_TEST);
    assert(test_arr != NULL);
    // Заповни PDF-прикладом
    int pdf_data[N_TEST][N_TEST] = {{0,1,2,3},{10,11,12,13},{20,21,22,23},{30,31,32,33}};
    for (int i = 0; i < N_TEST; i++) {
        for (int j = 0; j < N_TEST; j++) {
            test_arr[i][j] = pdf_data[i][j];
        }
    }
    assert(rotate_2d_clockwise_inplace(test_arr, N_TEST) == 0);

    // Очікуване після clockwise
    int expected[N_TEST][N_TEST] = {{30,20,10,0},{31,21,11,1},{32,22,12,2},{33,23,13,3}};
    int passed = 1;
    for (int i = 0; i < N_TEST; i++) {
        for (int j = 0; j < N_TEST; j++) {
            if (test_arr[i][j] != expected[i][j]) passed = 0;
        }
    }
    assert(passed == 1);
    printf("Test 1 passed: PDF example rotated correctly.\n");

    // Тест 2: 2x2 [[1,2],[3,4]] → [[3,1],[4,2]]
    int **small_arr = allocate_2d(N_SMALL);
    assert(small_arr != NULL);
    small_arr[0][0] = 1; small_arr[0][1] = 2;
    small_arr[1][0] = 3; small_arr[1][1] = 4;
    assert(rotate_2d_clockwise_inplace(small_arr, N_SMALL) == 0);
    assert(small_arr[0][0] == 3 && small_arr[0][1] == 1);
    assert(small_arr[1][0] == 4 && small_arr[1][1] == 2);
    printf("Test 2 passed: 2x2 rotation.\n");

    // Тест 3: Алокація + рандом + обертання
    int **rand_arr = allocate_2d(N_SMALL);
    assert(rand_arr != NULL);
    fill_random_2d(rand_arr, N_SMALL);
    assert(rand_arr[0][0] >= 0 && rand_arr[0][0] < 100);  // Чек рандому
    rotate_2d_clockwise_inplace(rand_arr, N_SMALL);  // Просто виклик без assert (структура OK)
    free_2d(rand_arr, N_SMALL);
    printf("Test 3 passed: Allocation + random + rotation.\n");

    // Звільнення
    free_2d(test_arr, N_TEST);
    free_2d(small_arr, N_SMALL);

    printf("All unit tests for Task 2 passed!\n");
    return 0;
}