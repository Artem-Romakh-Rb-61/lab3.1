
/*
 * Лабораторна робота № 3.1
 * Тема: Дослідження функції
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <math.h>

/* Обчислення математичної функції варіанта 14. */
double function(double x)
{
    return pow(x + 50, 5) * sin((x - 5) / 60.0)
           - pow(x - 15, 3) - 3 * x * x - 20;
}

/* Аналітичне обчислення першої похідної функції. */
double derivative(double x)
{
    return 5 * pow(x + 50, 4) * sin((x - 5) / 60.0)
           + pow(x + 50, 5) * cos((x - 5) / 60.0) / 60.0
           - 3 * pow(x - 15, 2) - 6 * x;
}

/**
 * Формування таблиці результатів обчислення.
 * Вказівник calculate визначає функцію обчислення.
 */
void printTable(double x1, double delta, int n,
                double (*calculate)(double))
{
    printf("+------+--------------+------------------+\n");
    printf("|  N   |      X       |      Result      |\n");
    printf("+------+--------------+------------------+\n");

    /* Послідовне обчислення значень у заданих точках. */
    for (int i = 0; i < n; i++)
    {
        double x = x1 + i * delta;

        printf("| %4d | %12.4f | %16.6e |\n",
               i + 1, x, calculate(x));
    }

    printf("+------+--------------+------------------+\n");
}

/**
 * Пошук проміжків можливої ізоляції коренів.
 * Аналізуються знаки функції у сусідніх точках.
 */
void findIntervals(double x1, double delta, int n)
{
    int count = 0;

    printf("\nRoot intervals:\n");

    for (int i = 0; i < n; i++)
    {
        double a = x1 + i * delta;
        double fa = function(a);

        /* Перевірка наявності точного кореня. */
        if (fa == 0.0)
        {
            printf("Root: x = %.6f\n", a);
            count++;
        }

        /* Перевірка зміни знака на сусідніх точках. */
        if (i < n - 1)
        {
            double b = x1 + (i + 1) * delta;
            double fb = function(b);

            if ((fa < 0 && fb > 0) ||
                (fa > 0 && fb < 0))
            {
                printf("[%10.4f; %10.4f]\n", a, b);
                count++;
            }
        }
    }

    /* Виведення підсумків пошуку. */
    if (count == 0)
        printf("No sign changes or exact roots found.\n");
    else
        printf("Intervals and exact roots: %d\n", count);
}

int main(void)
{
    double x1, x2, delta;
    int mode, n;

    /* Вибір способу введення початкових даних. */
    printf("1 - Number of points\n");
    printf("2 - Step size\n");
    printf("Select mode: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
    {
        printf("Invalid mode!\n");
        return 1;
    }

    /* Введення та валідація меж інтервалу. */
    printf("Enter X1 and X2: ");

    if (scanf("%lf %lf", &x1, &x2) != 2 ||
        !isfinite(x1) || !isfinite(x2) ||
        x1 >= x2 || !isfinite(x2 - x1))
    {
        printf("Invalid interval!\n");
        return 1;
    }

    /* Розрахунок кроку за кількістю точок. */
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
        /* Розрахунок кількості точок за заданим кроком. */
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

    /* Контроль допустимого кроку аргументу. */
    if (delta <= 0 || x1 + delta == x1)
    {
        printf("Step size is too small!\n");
        return 1;
    }

    /* Виведення початкових параметрів дослідження. */
    printf("\nX1 = %.4f\n", x1);
    printf("X2 = %.4f\n", x2);
    printf("N = %d\n", n);
    printf("Step = %.4f\n", delta);

    /* Побудова таблиці значень функції. */
    printf("\nFunction f(x):\n");
    printTable(x1, delta, n, function);

    /* Побудова таблиці значень похідної. */
    printf("\nDerivative f'(x):\n");
    printTable(x1, delta, n, derivative);

    /* Пошук проміжків зміни знака функції. */
    findIntervals(x1, delta, n);

    return 0;
}
