#include "bisection.h"
#include <stdio.h>

int main() {
    double a, b;
    double left = -10.0;      // Дефолт
    double right = 10.0;      // Дефолт
    double accuracy = 1e-6;   // Дефолт (0.000001)
    int iterations;

    printf("Введіть коефіцієнт a для g(x) = a*x + b: ");
    scanf("%lf", &a);
    printf("Введіть вільний член b: ");
    scanf("%lf", &b);

    double x = find_intersection(a, b, left, right, accuracy, &iterations);
    if (isnan(x)) {
        printf("Дійсний перетин не знайдено.\n");
    } else {
        double y = x;  // f(x) = x, тому y = x
        printf("Перетин в (x, y) ≈ (%.6f, %.6f)\n", x, y);
    }
    return 0;
}