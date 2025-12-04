#include "array_utils.h"
#include <stdlib.h>
#include <time.h>

// Алокація 2D-масиву
int **allocate_2d(int n) {
    int **arr = malloc(n * sizeof(int*)); // масив вказівників
    if (!arr) return NULL;
    for (int i = 0; i < n; i++) {
        arr[i] = malloc(n * sizeof(int)); // рядки 
        if (!arr[i]) {  // Error handling
            for (int j = 0; j < i; j++) free(arr[j]);
            free(arr);
            return NULL;
        }
    }
    return arr;
}

// Звільнення 2D-масиву
void free_2d(int **arr, int n) {
    if (!arr) return;
    for (int i = 0; i < n; i++) {
        free(arr[i]);
    }
    free(arr);
}

// Заповнення рандомами (srand в main!)
void fill_random_2d(int **arr, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            arr[i][j] = rand() % 100; //0-99
        }
    }
}

// Обертання 90° clockwise in-place (циклічний swap по шарах)
int rotate_2d_clockwise_inplace(int **arr, int n) {
    if (n <= 1) return 0; //0×0 або 1×1 - нічого обертати
    for (int layer = 0; layer < n / 2; layer++) { //кільця масиву
        int first = layer;
        int last = n - 1 - layer;
        for (int i = first; i < last; i++) {
            int offset = i - first;
            // Збережи top
            int top = arr[first][i];
            // left -> top
            arr[first][i] = arr[last - offset][first];
            // bottom -> left
            arr[last - offset][first] = arr[last][last - offset];
            // right -> bottom
            arr[last][last - offset] = arr[i][last];
            // top -> right
            arr[i][last] = top;
        }
    }
    return 0;
}