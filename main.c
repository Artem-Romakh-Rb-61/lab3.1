
/*
 * Лабораторна робота № 3.1
 * Тема: Дослідження функції
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <math.h>

/* Обчислення математичної функції. */
double function(double x)
{
    return pow(x + 50, 5) * sin((x - 5) / 60.0)
           - pow(x - 15, 3) - 3 * x * x - 20;
}

/* Обчислення першої похідної функції. */
double derivative(double x)
{
    return 5 * pow(x + 50, 4) * sin((x - 5) / 60.0)
           + pow(x + 50, 5) * cos((x - 5) / 60.0) / 60.0
           - 3 * pow(x - 15, 2) - 6 * x;
}

int main(void)
{
    double x1, x2, delta;
    int mode, n;

    /* Вибір способу формування таблиці. */
    printf("1 - Number of points\n");
    printf("2 - Step size\n");
    printf("Select mode: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
    {
        printf("Invalid mode!\n");
        return 1;
    }

    /* Введення та перевірка меж інтервалу. */
    printf("Enter X1 and X2: ");

    if (scanf("%lf %lf", &x1, &x2) != 2 ||
        !isfinite(x1) || !isfinite(x2) ||
        x1 >= x2 || !isfinite(x2 - x1))
    {
        printf("Invalid interval!\n");
        return 1;
    }

    /* Визначення кроку за кількістю точок. */
    if (mode == 1)
    {
        printf("Enter number of points: ");

        if (scanf("%d", &n) != 1 || n < 2 || n > 10000)
        {
            printf("Invalid number of points!\n");
            return 1;
        }

        delta = (x2 - x1) / (n - 1);
    }
    else
    {
        /* Визначення кількості точок за заданим кроком. */
        printf("Enter step size: ");

        if (scanf("%lf", &delta) != 1 ||
            !isfinite(delta) || delta <= 0 ||
            delta > x2 - x1 ||
            (x2 - x1) / delta >= 10000)
        {
            printf("Invalid step size!\n");
            return 1;
        }

        n = (int)((x2 - x1) / delta) + 1;
    }

    /* Контроль можливості зміни аргументу. */
    if (delta <= 0 || x1 + delta == x1)
    {
        printf("Step size is too small!\n");
        return 1;
    }

    /* Виведення перевірених початкових параметрів. */
    printf("\nX1 = %.4f\n", x1);
    printf("X2 = %.4f\n", x2);
    printf("N = %d\n", n);
    printf("Step = %.4f\n", delta);

    return 0;
}
