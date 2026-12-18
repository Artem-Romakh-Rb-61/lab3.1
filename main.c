
/*
 * Лабораторна робота № 3.1
 * Тема: Дослідження функції
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <math.h>

/* Обчислення значення функції варіанта 14. */
double function(double x)
{
    return pow(x + 50, 5) * sin((x - 5) / 60.0)
           - pow(x - 15, 3) - 3 * x * x - 20;
}

/**
 * Обчислення першої похідної функції.
 * Використано правила диференціювання добутку
 * та складеної математичної функції.
 */
double derivative(double x)
{
    return 5 * pow(x + 50, 4) * sin((x - 5) / 60.0)
           + pow(x + 50, 5) * cos((x - 5) / 60.0) / 60.0
           - 3 * pow(x - 15, 2) - 6 * x;
}

int main(void)
{
    double x;

    /* Введення та валідація аргументу. */
    printf("Enter x: ");

    if (scanf("%lf", &x) != 1 || !isfinite(x))
    {
        printf("Invalid input!\n");
        return 1;
    }

    /* Виведення значень функції та її похідної. */
    printf("f(x) = %.6f\n", function(x));
    printf("f'(x) = %.6f\n", derivative(x));

    return 0;
}
