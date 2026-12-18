
/*
 * Лабораторна робота № 3.1
 * Тема: Дослідження функції
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <math.h>

/**
 * Обчислює значення математичної функції варіанта 14.
 * Параметр x — аргумент функції.
 * Повертає обчислене значення f(x).
 */
double function(double x)
{
    return pow(x + 50, 5) * sin((x - 5) / 60.0)
           - pow(x - 15, 3) - 3 * x * x - 20;
}

int main(void)
{
    double x;

    /* Введення та перевірка аргументу функції. */
    printf("Enter x: ");

    if (scanf("%lf", &x) != 1 || !isfinite(x))
    {
        printf("Invalid input!\n");
        return 1;
    }

    /* Обчислення та виведення результату. */
    printf("f(x) = %.6f\n", function(x));

    return 0;
}
