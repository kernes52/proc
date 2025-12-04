#include "bisection.h" //заголовний файл 
#include <stdio.h>
#include <math.h>
#include <stdlib.h>  // Для NAN

static double h(double x, double a, double b) { //функція видима тільки всередині файлу bisection.c інші файли не можуть її викликати.
    return x - (a * x + b);  // h(x) = f(x) - g(x) функції перетинаються
}

double find_intersection(double a, double b, double left, double right, double accuracy, int *iterations) {
    if (iterations != NULL) {
        *iterations = 0;
    }

    // Спеціальний випадок: a ≈ 1
    if (fabs(a - 1.0) < accuracy) {
        if (fabs(b) < accuracy) {
            printf("Нескінченна кількість перетинів (f(x) == g(x) для всіх x)\n");
        } else {
            printf("Перетинів немає (паралельні прямі, різні)\n");
        }
        return NAN;
    }

    // Перевірка зміни знаку в [left, right]
    double h_left = h(left, a, b);
    double h_right = h(right, a, b);
    if (h_left * h_right > 0) {  // Той самий знак або нуль
        printf("Немає зміни знаку в [%.2f, %.2f]; корінь не зафіксовано\n", left, right);
        return NAN;
    }
    //МЕТОД БІСЕКЦІЇ
    double mid;
    int max_iter = 1000;  // Захист від зациклення
    while (fabs(right - left) > accuracy && *iterations < max_iter) {
        mid = (left + right) / 2.0;
        double h_mid = h(mid, a, b);

        if (fabs(h_mid) < accuracy) { //значення h в середній точці
            if (iterations != NULL) (*iterations)++;
            return mid;
        }

        if (h_left * h_mid < 0.0) {
            right = mid;
        } else {
            left = mid;
            h_left = h_mid;
        }
        if (iterations != NULL) (*iterations)++;
    }
    //Повернення результату
    double approx_x = (left + right) / 2.0;
    printf("Кількість ітерацій: %d\n", *iterations);
    return approx_x;
}


