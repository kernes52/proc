#include "array_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void process_2d_array(void) {
    int n;
    printf("Enter the size of the array (N): ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("Invalid size\n");
        return;
    }
    
    int arr[n][n];
    
    srand(time(NULL));
    
    int* ptr = (int*)arr;
    for (int i = 0; i < n * n; i++) {
        *(ptr + i) = rand() % 11;
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int* row_ptr = (int*)arr + i * n;
            printf("%d ", *(row_ptr + j));
        }
        printf("\n");
    }
    
    int main_diagonal_sum = 0;
    for (int i = 0; i < n; i++) {
        int* row_ptr = (int*)arr + i * n;
        main_diagonal_sum += *(row_ptr + i);
    }
    
    int secondary_diagonal_sum = 0;
    for (int i = 0; i < n; i++) {
        int* row_ptr = (int*)arr + i * n;
        secondary_diagonal_sum += *(row_ptr + (n - 1 - i));
    }
    
    printf("Sum of the main diagonal: %d\n", main_diagonal_sum);
    printf("Sum of the second diagonal: %d\n", secondary_diagonal_sum);
}