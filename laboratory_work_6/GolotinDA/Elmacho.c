#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <locale.h>
#include <unistd.h>

#define pi 3.1415926535
#define Double_min 1e-10

int scan_double(double *n) {
    while (1) {
        int c;
        if (scanf("%lf", n) == 1) {
            while ((c = getchar()) != '\n' && c != EOF) {}
            return 1;
        }
        while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Ошибка ввода! Попробуйте снова.\n");
    }
}

int scan_int(int *n) {
    while (1) {
        int c;
        if (scanf("%d", n) == 1) {
            while ((c = getchar()) != '\n' && c != EOF) {}
            return 1;
        }
        while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Ошибка ввода! Попробуйте снова.\n");
    }
}

double tayler_sin(double x, int n, double acur, int *sl_out) {
    int sl = 0;
    while (x - pi > 0) x -= 2*pi;
    while (x + pi < 0) x += 2*pi;
    double *Pudge = malloc((n+1)*sizeof(double));
    if (Pudge == NULL) exit(1);
    for (int i = 0; i <= n; i++) Pudge[i] = 0.0;
    double sinis = 0.0;
    double factoria = 1.0;
    for (int i = 1; i <= n; i++) {
        factoria = factoria * i;
        if (i % 2 == 1) {
            double term;
            if (i >= 3 && (i - 3) % 4 == 0) term = (-1) * pow(x, i) / factoria;
            else term = pow(x, i) / factoria;
            if (fabs(term) < acur) break;
            Pudge[i] = term;
            sl++;
        }
    }
    for (int i = n; i > 0; i--) sinis += Pudge[i];
    if (sl_out != NULL) *sl_out = sl;
    free(Pudge);
    return sinis;
}

double tayler_cos(double x, int n, double acur, int *sl_out) {
    int sl = 1;
    while (x - pi > 0) x -= 2*pi;
    while (x + pi < 0) x += 2*pi;
    double *Pudge = malloc((n+1)*sizeof(double));
    if (Pudge == NULL) exit(1);
    for (int i = 0; i <= n; i++) Pudge[i] = 0.0;
    double cosis = 1.0;
    double factoria = 1.0;
    for (int i = 1; i <= n; i++) {
        factoria = factoria * i;
        if (i % 2 == 0) {
            double term;
            if (i >= 4 && i % 4 == 0) term = pow(x, i) / factoria;
            else term = (-1) * pow(x, i) / factoria;
            if (fabs(term) < acur) break;
            Pudge[i] = term;
            sl++;
        }
    }
    for (int i = n; i > 0; i--) cosis += Pudge[i];
    if (sl_out != NULL) *sl_out = sl;
    free(Pudge);
    return cosis;
}

double tayler_exp(double x, int n, double acur, int *sl_out) {
    int sl = 1;
    double *Pudge = malloc((n+1)*sizeof(double));
    if (Pudge == NULL) exit(1);
    for (int i = 0; i <= n; i++) Pudge[i] = 0.0;
    double expis = 1.0;
    double factoria = 1.0;
    for (int i = 1; i <= n; i++) {
        factoria = factoria * i;
        double term = pow(x, i) / factoria;
        if (fabs(term) < acur) break;
        Pudge[i] = term;
        sl++;
    }
    for (int i = n; i > 0; i--) expis += Pudge[i];
    if (sl_out != NULL) *sl_out = sl;
    free(Pudge);
    return expis;
}

double tayler_sec(double x, int n, double acur, int *sl_out) {
    if (fabs(tayler_cos(x, n, acur, sl_out)) < Double_min) return INFINITY;
    return 1.0 / tayler_cos(x, n, acur, sl_out);
}

double etalon_sin(double x, int n, double acur, int *sl_out) {
    (void)n; (void)acur; (void)sl_out;
    return sin(x);
}

double etalon_cos(double x, int n, double acur, int *sl_out) {
    (void)n; (void)acur; (void)sl_out;
    return cos(x);
}

double etalon_exp(double x, int n, double acur, int *sl_out) {
    (void)n; (void)acur; (void)sl_out;
    return exp(x);
}

double etalon_sec(double x, int n, double acur, int *sl_out) {
    (void)n; (void)acur; (void)sl_out;
    return 1.0 / cos(x);
}

int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    double (*tayler_funcs[4])(double, int, double, int *) = {
        tayler_sin, tayler_cos, tayler_exp, tayler_sec
    };
    double (*etalon_funcs[4])(double, int, double, int *) = {
        etalon_sin, etalon_cos, etalon_exp, etalon_sec
    };

    int flag, func, n;
    double x, acur;
    printf("Выбор режима:\n 1.Однократный расчет функции в заданной точке.\n 2.Серийный эксперимент.\n");
    scan_int(&flag);
    switch (flag) {
        case 1:
            printf("Выбор функции:\n 1.sin(x)\n 2.cos(x)\n 3.exp(x)\n 4.sec(x)\n");
            scan_int(&func);
            if (func < 1 || func > 4) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            printf("Задайте точку x, в которой необходимо вычислить значение:\n");
            scan_double(&x);
            printf("Задайте точность вычисления (от 0.000001 и больше):\n");
            scan_double(&acur);
            printf("Прочитано: %g\n", acur);
            if (acur - 0.000001 < 0.0 || acur - 1.0 > 0) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            printf("Введите число элементов ряда для выполнения расчета (N - от 1 до 1000):\n");
            scan_int(&n);
            if (n < 1 || n > 1000) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            {
                int sl;
                double approx = tayler_funcs[func - 1](x, n, acur, &sl);
                double exact  = etalon_funcs[func - 1](x, n, acur, &sl);
                printf("Эталонная: %lf\nОценка: %lf\nРазница: %lf\nКоличество значимых слагаемых: %d\n",
                       exact, approx, fabs(approx - exact), sl);
            }
            break;
        case 2:
            printf("Выбор функции:\n 1.sin(x)\n 2.cos(x)\n 3.exp(x)\n 4.sec(x)\n");
            scan_int(&func);
            if (func < 1 || func > 4) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            printf("Задайте точку x, в которой необходимо вычислить значение:\n");
            scan_double(&x);
            printf("Задайте число экспериментов (от 1 до 25):\n");
            scan_int(&n);
            if (n < 1 || n > 25) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            {
                double exact = etalon_funcs[func - 1](x, 0, 0.0, NULL);
                printf("Эталонное значение: %lf\n", exact);
                printf("N   Оценка   Разница\n");
                for (int i = 1; i <= n; i++) {
                    double approx = tayler_funcs[func - 1](x, i, 0.0, NULL);
                    printf("%d   %lf   %lf\n", i, approx, fabs(approx - exact));
                }
            }
            break;
        default:
            printf("Ошибка ввода!\n");
            exit(1);
    }
}

