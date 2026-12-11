#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <conio.h>

#define ROWS 14

double f(double);
{
    return pow(x - 10.0, 3.0) * sin((x + 10.0) / 100.0) - 10.0 * x + 12.0;
}
double g1(double x)
{
    return 3.0 * pow(x - 10.0, 2.0) * sin((x + 10.0) / 100.0)
        + 0.01 * pow(x - 10.0, 3.0) * cos((x + 10.0) / 100.0) - 10.0;
}
double g2(double b)
{
    return (f(b + 0.001) - f(b)) / 0.001;
}

int main()
{
    unsigned int var = 0;
    int N = 0;
    int i = 0;
    double X1 = 0.0, X2 = 0.0, delta = 0.0;
    double x = 0.0, y = 0.0, d1 = 0.0, d2 = 0.0;
    double xp = 0.0, yp = 0.0;
    int n1 = 0;
    int limit = 0;
    int n2 = 1;

    printf("Enter variant (1 or 2): ");
    scanf("%u", &var);
    while (var != 1 && var != 2)
    {
        printf("Incorrect number entered, please enter again: ");
        scanf("%u", &var);
    }

    printf("Enter X1: ");
    scanf("%lf", &X1);
    printf("Enter X2: ");
    scanf("%lf", &X2);

    switch (var)
    {
    case 1:
        printf("Enter N: ");
        scanf("%d", &N);
        while (N <= 1)
        {
            printf("Incorrect number entered, please enter again: ");
            scanf("%d", &N);
        }
        delta = (X2 - X1) / (N - 1);
        break;

    case 2:
        printf("Enter delta: ");
        scanf("%lf", &delta);
        while ((X1 > X2 && delta > 0.0) || (X2 > X1 && delta < 0.0) || (X1 != X2 && delta == 0.0))
        {
            printf("Incorrect number entered, please enter again: ");
            scanf("%lf", &delta);
        }

        if (delta == 0.0)
        {
            N = 1;
        }
        else
        {
            N = (int)((X2 - X1) / delta + 1.000001);
        }
        break;
    }

    system("cls");
    printf("\n====================================================================================\n");
    printf("Zaitsev Arseniy(variant 13):\n");
    printf("  X1    = %.4f\n", X1);
    printf("  X2    = %.4f\n", X2);
    printf("  delta = %.6f\n", delta);
    printf("  N     = %d\n", N);
    printf("====================================================================================\n\n");

    printf("+-------+-----------------+------------------+------------------+------------------+\n");
    printf("|   N   |        x        |       f(x)       |      g1(x)       |      g2(x)       |\n");
    printf("+-------+-----------------+------------------+------------------+------------------+\n");
    limit = 9;
    for (i = 0; i < N; i++)
    {
        x = X1 + i * delta;
        y = f(x);
        d1 = g1(x);
        d2 = g2(x);

        printf("| %5d | %15.6lf | %16.6lf | %16.6lf | %16.6lf |\n", i + 1, x, y, d1, d2);
        printf("+-------+-----------------+------------------+------------------+------------------+\n");
        n1++;
        if (n1 >= limit && i < N - 1)
        {
            if (n2 == 1)
            {
                printf("Press Any Key to Continue...");
                _getch();
                printf("\r                            \r");
                n2 = 0;
            }
            else
            {
                _getch();
            }
            n1 = 0;
            limit = ROWS;
        }
    }

    printf("\nSign change:\n");
    for (i = 0; i < N; i++)
    {
        x = X1 + i * delta;
        y = f(x);
        if (i > 0 && yp * y < 0)
        {
            printf("[%lf ; %lf]\n", xp, x);
        }
        xp = x;
        yp = y;
    }

    return 0;
}