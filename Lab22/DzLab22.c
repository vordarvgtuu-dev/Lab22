#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>
#define SCREENW 60
#define SCREENH 40

typedef double (*TFun)(double);


// Y(x) = ln(|sqrt(x^3)|), при x > 0
double Y(double x) {
    if (x <= 0.0) {
        return NAN;
    }
    return log(fabs(sqrt(pow(x, 3))));
}

// V(x) — кусочно-заданная функция
double V(double x) {
    if (x > 1.0) {
        double t = tan(x * x - 1.0);
        if (t < 0.0) {
            return NAN;
        }
        return sqrt(t);
    }
    else if (x >= 0.0 && x <= 1.0) {
        return -2.0 * x;
    }
    else {
        return exp(cos(x));
    }
}

// S(x) — сумма четырех слагаемых
double S(double x) {
    if (x == -1.0) {
        return NAN;
    }
    double t = (x - 1.0) / (x + 1.0);
    return t + (1.0 / 3.0) * pow(t, 3) + (1.0 / 5.0) * pow(t, 5) + (1.0 / 7.0) * pow(t, 7);
}

// Функция печати таблицы значений 
void print_table(TFun f, double a, double b, double h) {
    printf("\n.------------.----------------.\n");

    printf("| %-10s | %-14s |\n", "x", "f(x)");

    printf(":------------+----------------:\n");

    for (double x = a; x <= b + h / 2.0; x += h) {
        double res = f(x);
        if (isnan(res)) {
            printf("| %-10.4lf | %-14s |\n", x, "не определена");
        }
        else {
            printf("| %-10.4lf | %-14.6lf |\n", x, res);
        }
    }
    printf("'------------'----------------'\n");
}

// Построение графика функции
void plot(double x0, double x1, TFun f) {
    char screen[SCREENW][SCREENH];
    double x, y[SCREENW];

    double ymin = 1e9, ymax = -1e9;
    double hx, hy;

    int i, j;
    int xz, yz;
    int has_valid_points = 0;

    hx = (x1 - x0) / (SCREENW - 1);

    for (i = 0, x = x0; i < SCREENW; ++i, x += hx) {
        y[i] = f(x);
        if (!isnan(y[i]) && !isinf(y[i])) {
            if (y[i] < ymin) ymin = y[i];
            if (y[i] > ymax) ymax = y[i];
            has_valid_points = 1;
        }
    }

    if (!has_valid_points) {
        printf("На данном интервале функция не определена.\n");
        return;
    }

    if (ymin > 0) ymin = 0;
    if (ymax < 0) ymax = 0;
    if (ymax == ymin) {
        ymax += 1.0;
        ymin -= 1.0;
    }

    hy = (ymax - ymin) / (SCREENH - 1);
    yz = (int)floor(ymax / hy + 0.5);
    xz = (int)floor((0.0 - x0) / hx + 0.5);

    // Построение осей и заполнение пробелами
    for (j = 0; j < SCREENH; ++j) {
        for (i = 0; i < SCREENW; ++i) {
            if (j == yz && i == xz) screen[i][j] = '+';
            else if (j == yz) screen[i][j] = '-';
            else if (i == xz) screen[i][j] = '|';
            else screen[i][j] = ' ';
        }
    }

    // Определение положения точек функции
    for (i = 0; i < SCREENW; ++i) {
        if (!isnan(y[i]) && !isinf(y[i])) {
            j = (int)floor((ymax - y[i]) / hy + 0.5);
            if (j >= 0 && j < SCREENH) {
                screen[i][j] = '*';
            }
        }
    }

    // Печать графика
    printf("\n");
    for (j = 0; j < SCREENH; ++j) {
        for (i = 0; i < SCREENW; ++i) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

// максимум на массиве x
double calculate(TFun prtf, double* x, int n) {
    int found = 0;
    double max_val = 0.0;

    for (int i = 0; i < n; i++) {
        double current_val = prtf(x[i]);
        if (!isnan(current_val)) {
            if (!found || current_val > max_val) {
                max_val = current_val;
                found = 1;
            }
        }
    }

    return found ? max_val : NAN;
}


TFun choose_function(void) {
    int f_choice;
    printf("\nВыберите функцию:\n");
    printf("1 - S(x)\n");
    printf("2 - V(x)\n");
    printf("3 - Y(x)\n");
    printf("Ваш выбор: ");
    scanf("%d", &f_choice);

    switch (f_choice) {
    case 1: return S;
    case 2: return V;
    case 3: return Y;
    default:
        printf("Неверный выбор, по умолчанию выбрана S(x).\n");
        return S;
    }
}

int main(void) {
    SetConsoleOutputCP(65001);

    int choice;
    TFun selected_func = NULL;

    do {
        printf("\nМЕНЮ\n");
        printf("1. Вычислить значение функции в точке\n");
        printf("2. Табулировать функцию на интервале\n");

        printf("3. Выполнить операцию (построить график)\n");
        printf("4. Индивидуальное задание (максимум на массиве)\n");
        printf("0. Выход\n");
        printf("Выберите пункт меню: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: {
            selected_func = choose_function();
            double x;
            printf("Введите значение x: ");
            scanf("%lf", &x);
            double res = selected_func(x);
            if (isnan(res)) {
                printf("Функция в точке x = %.4lf не определена.\n", x);
            }
            else {
                printf("Значение функции f(%.4lf) = %.6lf\n", x, res);
            }
            break;
        }

        case 2: {
            selected_func = choose_function();
            double a, b, h;
            printf("Введите начало интервала a: ");
            scanf("%lf", &a);
            printf("Введите конец интервала b: ");
            scanf("%lf", &b);
            printf("Введите шаг табуляции h: ");
            scanf("%lf", &h);
            if (h <= 0 || a > b) {
                printf("Ошибка: некорректный интервал или шаг.\n");
            }
            else {
                print_table(selected_func, a, b, h);
            }
            break;
        }

        case 3: {
            selected_func = choose_function();
            double x0, x1;
            printf("Введите левую границу графика x0: ");
            scanf("%lf", &x0);
            printf("Введите правую границу графика x1: ");
            scanf("%lf", &x1);
            if (x0 >= x1) {
                printf("Ошибка: x0 должно быть меньше x1.\n");
            }
            else {
                plot(x0, x1, selected_func);
            }
            break;
        }


        case 4: {
            selected_func = choose_function();
            double arr_x[] = { -0.5, 0.2, 0.8, 1.2, 2.0 };
            int n = sizeof(arr_x) / sizeof(arr_x);
            printf("Тестовый массив x: { -0.5, 0.2, 0.8, 1.2, 2.0 }\n");
            double max_v = calculate(selected_func, arr_x, n);
            if (isnan(max_v)) {
                printf("Функция не определена ни в одной точке массива.\n");
            }
            else {
                printf("Максимальное значение функции на массиве: %.6lf\n", max_v);
            }
            break;
        }

        case 0:
            printf("Выход из программы.\n");
            break;
        default:
            printf("Неверный пункт меню. Попробуйте снова.\n");
        }
    } while (choice != 0);


    return 0;
}
