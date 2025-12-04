#include "array_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 4 //Всюди де написано N, підставиться 4 -Макрос 

// Друк (як у PDF)
void print_2d(int **arr, int n, const char *title) {
    printf("%s:\n", title);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%3d ", arr[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));  // Різні рандоми!

    int **array = allocate_2d(N);
    if (!array) {
        printf("Помилка алокації!\n");
        return 1;
    }
    fill_random_2d(array, N);
    print_2d(array, N, "2D Array elements:");

    rotate_2d_clockwise_inplace(array, N);
    print_2d(array, N, "2D Array elements after rotation (90° clockwise):");

    printf("Time complexity: O(N^2) — кожен елемент обробляється O(1) раз.\n");
    printf("Space complexity: O(1) — in-place (тільки temp).\n");

    free_2d(array, N);
    return 0;
}