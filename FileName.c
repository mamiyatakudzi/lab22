#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef double (*TFun)(double);

double Y(double x);
double V(double x);
double S(double x);

void t_rez(TFun f, double xn, double xk, double h);
void plot(double x0, double x1, TFun f);
double calculate(TFun prtf, double* x, int n);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    int menu = 0;
    int func_choice;
    TFun f = NULL;

    double x, a, b, h;
    double arr[100];
    int n, i;

    while (menu != 5)
    {
        printf("\n---------------- меню ----------------\n");
        printf("1. Вычислить значение функции в точке\n");
        printf("2. Табулировать функцию на интервале\n");
        printf("3. Выполнить операцию (построить график)\n");
        printf("4. Индивидуальное задание (модуль разности max и min)\n");
        printf("5 Выход\n");
        printf("Выберите пункт меню: ");
        scanf("%d", &menu);

        if (menu == 5)
        {
            printf("Выход из программы.\n");
            break;
        }

        if (menu < 1 || menu > 5)
        {
            printf("ошибка: неверный пункт меню!\n");
            continue;
        }

        printf("\nВыберите функцию:\n");
        printf("1 - Y(x)\n");
        printf("2 - V(x)\n");
        printf("3 - S(x)\n");
        printf("Ваш выбор: ");
        scanf("%d", &func_choice);

        if (func_choice == 1) f = Y;
        else if (func_choice == 2) f = V;
        else if (func_choice == 3) f = S;
        else
        {
            printf("Ошибка: неверный номер функции!\n");
            continue;
        }

        switch (menu)
        {
        case 1:
            printf("Введите значение x: ");
            scanf("%lf", &x);
            if (func_choice == 1 && x <= 0)
                printf("Ошибка: для Y(x) требуется x > 0!\n");
            else if (func_choice == 2 && x > 1 && tan(x * x - 1) < 0)
                printf("Ошибка: для V(x) подкоренное выражение tg(x^2 - 1) < 0!\n");
            else if (func_choice == 3 && fabs(x + 1.0) < 1e-9)
                printf("Ошибка: для S(x) деление на ноль при x = -1!\n");
            else
                printf("Результат: f(%.4lf) = %.6lf\n", x, f(x));
            break;

        case 2:
            printf("Введите начало интервала a, конец b и шаг h: ");
            scanf("%lf %lf %lf", &a, &b, &h);
            if (h <= 0 || a > b)
                printf("Ошибка: некорректный интервал или шаг!\n");
            else
                t_rez(f, a, b, h);
            break;

        case 3:
            printf("Введите границы графика x0 и x1: ");
            scanf("%lf %lf", &a, &b);
            if (a >= b)
                printf("Ошибка: x0 должно быть меньше x1\n");
            else
                plot(a, b, f);
            break;

        case 4:
            printf("Введите количество элементов массива n (от 1 до 100): ");
            scanf("%d", &n);
            if (n <= 0 || n > 100)
            {
                printf("Ошибка: некорректный размер массива!\n");
                break;
            }
            printf("Введите %d значений массива x:\n", n);
            for (i = 0; i < n; i++)
            {
                printf("x[%d] = ", i);
                scanf("%lf", &arr[i]);
            }
            printf("Модуль разности max и min значений функции = %.6lf\n", calculate(f, arr, n));
            break;
        }
    }

    return 0;
}

double Y(double x)
{
    return log(fabs(sqrt(pow(x, 3))));
}

double V(double x)
{
    if (x > 1)
    {
        return sqrt(tan(x * x - 1));
    }
    else if (x >= 0 && x <= 1)
    {
        return -2 * x;
    }
    else
    {
        return exp(cos(x));
    }
}

double S(double x)
{
    double t = (x - 1) / (x + 1);
    double sum = t + (1.0 / 3.0) * pow(t, 3) + (1.0 / 5.0) * pow(t, 5) + (1.0 / 7.0) * pow(t, 7);
    return sum;
}

void t_rez(TFun f, double xn, double xk, double h)
{
    double x;
    printf("\n-----------------------------\n");
    for (x = xn; x <= xk + h / 1000.0; x += h)
    {
        if (f == Y && x <= 0)
        {
            printf(" x = %6.2lf,  не входит в ОДЗ\n", x);
            continue;
        }
        if (f == V && x > 1 && tan(x * x - 1) < 0)
        {
            printf(" x = %6.2lf,  не входит в ОДЗ\n", x);
            continue;
        }
        if (f == S && fabs(x + 1.0) < 1e-9)
        {
            printf(" x = %6.2lf,  не входит в ОДЗ\n", x);
            continue;
        }

        printf(" x = %6.2lf,  y = %10.4lf\n", x, f(x));
    }
    printf("-----------------------------\n");
}

void plot(double x0, double x1, TFun f)
{
    int SCREENW = 60, SCREENH = 25;
    char screen[60][25];
    double x, y[60];
    int valid[60];
    double ymin = 0, ymax = 0;
    double hx, hy;
    int i, j;
    int xz, yz;
    int first = 1;

    hx = (x1 - x0) / (SCREENW - 1);
    for (i = 0, x = x0; i < SCREENW; ++i, x += hx)
    {
        valid[i] = 1;
        if ((f == Y && x <= 0) ||
            (f == V && x > 1 && tan(x * x - 1) < 0) ||
            (f == S && fabs(x + 1.0) < 1e-9))
        {
            valid[i] = 0;
            continue;
        }

        y[i] = f(x);
        if (first)
        {
            ymin = y[i];
            ymax = y[i];
            first = 0;
        }
        if (y[i] < ymin) ymin = y[i];
        if (y[i] > ymax) ymax = y[i];
    }

    if (ymax == ymin) ymax = ymin + 1.0;

    hy = (ymax - ymin) / (SCREENH - 1);
    yz = (int)floor(ymax / hy + 0.5);
    xz = (int)floor((0.0 - x0) / hx + 0.5);

    for (j = 0; j < SCREENH; ++j)
    {
        for (i = 0; i < SCREENW; ++i)
        {
            if (j == yz && i == xz) screen[i][j] = '+';
            else if (j == yz) screen[i][j] = '-';
            else if (i == xz) screen[i][j] = '|';
            else screen[i][j] = ' ';
        }
    }

    for (i = 0; i < SCREENW; ++i)
    {
        if (!valid[i]) continue;
        j = (int)floor((ymax - y[i]) / hy + 0.5);
        if (j >= 0 && j < SCREENH)
            screen[i][j] = '*';
    }

    printf("\n");
    for (j = 0; j < SCREENH; ++j)
    {
        for (i = 0; i < SCREENW; ++i)
            putchar(screen[i][j]);
        putchar('\n');
    }
}

double calculate(TFun prtf, double* x, int n)
{
    int i;
    double val;
    double min_y = 0, max_y = 0;
    int first = 1;

    for (i = 0; i < n; i++)
    {
        if (prtf == Y && x[i] <= 0)
        {
            printf("элемент x[%d] = %.2lf не входит в ОДЗ. пропущен.\n", i, x[i]);
            continue;
        }
        if (prtf == V && x[i] > 1 && tan(x[i] * x[i] - 1) < 0)
        {
            printf("Элемент x[%d] = %.2lf не входит в ОДЗ, пропущен.\n", i, x[i]);
            continue;
        }
        if (prtf == S && fabs(x[i] + 1.0) < 1e-9)
        {
            printf("Элемент x[%d] = %.2lf не входит в ОДЗю пропущен.\n", i, x[i]);
            continue;
        }

        val = prtf(x[i]);
        if (first)
        {
            min_y = val;
            max_y = val;
            first = 0;
        }
        else
        {
            if (val < min_y) min_y = val;
            if (val > max_y) max_y = val;
        }
    }

    if (first)
    {
        printf("ошибка:ни один элемент массива не входит в ОДЗ!\n");
        return 0;
    }

    return fabs(max_y - min_y);
}
