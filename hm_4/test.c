#include "bisection.h"
#include <stdio.h>
#include <assert.h>
#include <math.h>

int main() {
    int iterations;
    double tol = 1e-5;  // Допуск для апроксимації (0.000001)

    // Тест 1: a=0, b=5; точне x=5 (h(x)=x - 5=0)
    double res = find_intersection(0.0, 5.0, -10.0, 10.0, 1e-6, &iterations);
    assert(fabs(res - 5.0) < tol);
    assert(iterations > 0 && iterations < 50);
    printf("Тест 1 пройдено: a=0, b=5 (x ≈ 5.0)\n");

    // Тест 2: a=2, b=3; точне x = -3 (h(x)=(1-2)x -3 = -x -3=0 => x=-3)
    res = find_intersection(2.0, 3.0, -10.0, 10.0, 1e-6, &iterations);
    assert(fabs(res + 3.0) < tol);
    printf("Тест 2 пройдено: a=2, b=3 (x ≈ -3.0)\n");

    // Тест 3: Немає перетину (a=1, b=1)
    res = find_intersection(1.0, 1.0, -10.0, 10.0, 1e-6, &iterations);
    assert(isnan(res));
    printf("Тест 3 пройдено: Немає перетину (a=1, b=1)\n");

    // Тест 4: Нескінченні (a=1, b=0)
    res = find_intersection(1.0, 0.0, -10.0, 10.0, 1e-6, &iterations);
    assert(isnan(res));
    printf("Тест 4 пройдено: Нескінченні перетини (a=1, b=0)\n");

    // Тест 5: Некоректний інтервал (корінь поза, напр. a=0, b=15; корінь=15 >10)
    res = find_intersection(0.0, 15.0, -10.0, 10.0, 1e-6, &iterations);
    assert(isnan(res));
    printf("Тест 5 пройдено: Некоректний інтервал (корінь поза)\n");

    res = find_intersection(0.0, 15.0, -10.0, 10.0, 30, &iterations);
    assert(isnan(res));
    printf("Тест 6 пройдено: Низька точність\n");

    res = find_intersection(0.0, 10.0, -10.0, 10.0, 1e-6, &iterations);
    assert(fabs(res - 10.0) < tol);
    printf("Тест 7: перетин на межі інтервалу\n");


    res = find_intersection(10.0, 0.0, -10.0, 10.0, 1e-6, &iterations);
    assert(fabs(res - 10.0) < tol);
    printf("Тест 8: перетин на межі інтервалу\n");

    printf("Всі тести пройдено!\n");
    return 0;
}