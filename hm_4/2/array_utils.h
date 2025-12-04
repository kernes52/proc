#ifndef ARRAY_UTILS_H
#define ARRAY_UTILS_H

/**
 * Обертає квадратний 2D-масив на 90° за годинниковою стрілкою in-place (O(1) простір).
 * @param arr Масив (змінюється!)
 * @param n Розмір (N x N)
 * @return 0 успіх
 */
int rotate_2d_clockwise_inplace(int **arr, int n);

/**
 * Заповнює 2D-масив рандомними числами 0-99.
 * @param arr Масив
 * @param n Розмір
 */
void fill_random_2d(int **arr, int n);

/**
 * Алокація 2D-масиву (утиліта).
 * @param n Розмір
 * @return arr або NULL
 */
int **allocate_2d(int n);

/**
 * Звільнення 2D-масиву.
 * @param arr Масив
 * @param n Розмір
 */
void free_2d(int **arr, int n);

#endif