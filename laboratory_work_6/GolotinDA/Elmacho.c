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
    while (x-pi>0) {
        x -= 2*pi;
    }
    while (x+pi<0) {
        x += 2*pi;
    }
    double *Pudge = malloc((n+1)*sizeof(double));
    if (Pudge == NULL) exit(1);
    for (int i = 0; i<=n; i++) {
        Pudge[i] = 0.0;
    }
    double sinis = 0.0;
    double factoria = 1.0;
    for (int i = 1; i<=n; i++) {
        factoria = factoria*i;
        if (i % 2 == 1) {
            double term;
            if (i >= 3 && (i - 3) % 4 == 0) {
                term = (-1) * pow(x, i) / factoria;
            } else {
                term = pow(x, i) / factoria;
            }
            if (fabs(term) < acur) {
                break;
            }
            Pudge[i] = term;
            sl++;
        }
    }
    for (int i = n; i>0; i--) {
        sinis += Pudge[i];
    }
    if (sl_out != NULL) {
        *sl_out = sl;
    }
    free(Pudge);
    return sinis;
}

double tayler_cos(double x, int n, double acur, int *sl_out) {
    int sl = 1;
    while (x-pi>0) {
        x -= 2*pi;
    }
    while (x+pi<0) {
        x += 2*pi;
    }
    double *Pudge = malloc((n+1)*sizeof(double));
    if (Pudge == NULL) exit(1);
    for (int i = 0; i<=n; i++) {
        Pudge[i] = 0.0;
    }
    double cosis = 1.0;
    double factoria = 1.0;
    for (int i = 1; i<=n; i++) {
        factoria = factoria*i;
        if (i % 2 == 0) {
            double term;
            if (i >= 4 && i % 4 == 0) {
                term = pow(x, i) / factoria;
            } else {
                term = (-1) * pow(x, i) / factoria;
            }
            if (fabs(term) < acur) {
                break;
            }
            Pudge[i] = term;
            sl++;
        }
    }
    for (int i = n; i>0; i--) {
        cosis += Pudge[i];
    }
    if (sl_out != NULL) {
        *sl_out = sl;
    }
    free(Pudge);
    return cosis;
}

double tayler_exp(double x, int n, double acur, int *sl_out) {
    int sl = 1;
    double *Pudge = malloc((n+1)*sizeof(double));
    if (Pudge == NULL) exit(1);
    for (int i = 0; i<=n; i++) {
        Pudge[i] = 0.0;
    }
    double expis = 1.0;
    double factoria = 1.0;
    for (int i = 1; i<=n; i++) {
        factoria = factoria*i;
        double term = pow(x, i) / factoria;
        if (fabs(term) < acur) {
            break;
        }
        Pudge[i] = term;
        sl++;
    }
    for (int i = n; i>0; i--) {
        expis += Pudge[i];
    }
    if (sl_out != NULL) {
        *sl_out = sl;
    }
    free(Pudge);
    return expis;
}

double tayler_sec(double x, int n, double acur, int *sl_out) {
    if (fabs(tayler_cos(x, n, acur, sl_out)) < Double_min) {
        return INFINITY;
    }
    double secis = 1.0/tayler_cos(x, n, acur, sl_out);
    return secis;
}

int main() {
    setlocale(LC_ALL, "Russian");
    int flag, func, n;
    double x, acur;
    printf("Выбор режима:\n 1.Однократный расчет функции в заданной точке.\n 2.Серийный эксперимент.\n");
    scan_int(&flag);
    switch (flag){
        case 1:
            printf("Выбор функции:\n 1.sin(x)\n 2.cos(x)\n 3.exp(x)\n 4.sec(x)\n");
            scan_int(&func);
            printf("Задайте точку x, в которой необходимо вычислить значение:\n");
            scan_double(&x);
            printf("Задайте точность вычисления (от 0.000001 и больше):\n");
            scan_double(&acur);
            if (acur-0.000001 < 0.0 || acur-1.0 > 0) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            printf("Введите число элементов ряда для выполнения расчета (N - от 1 до 1000):\n");
            scan_int(&n);
            if (n<1 || n>1000) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            switch (func) {
                case 1:{
                    int sl;
                    double sinis = tayler_sin(x, n, acur, &sl);
                    printf("Эталонная: %lf\nОценка: %lf\nРазница: %lf\nКоличество значимых слагаемых: %d\n", sin(x), sinis, fabs(sinis-sin(x)), sl);
                    break;
                }
                case 2:{
                    int sl;
                    double cosis = tayler_cos(x, n, acur, &sl);
                    printf("Эталонная: %lf\nОценка: %lf\nРазница: %lf\nКоличество значимых слагаемых: %d\n", cosis, cos(x), fabs(cosis-cos(x)), sl);
                    break;
                }
                case 3:{
                    int sl;
                    double expis = tayler_exp(x, n, acur, &sl);
                    printf("Эталонная: %lf\nОценка: %lf\nРазница: %lf\nКоличество значимых слагаемых: %d\n", expis, exp(x), fabs(expis-exp(x)), sl);
                    break;
                }
                case 4:{
                    int sl;
                    double secis = tayler_sec(x, n, acur, &sl);
                    printf("Эталонная: %lf\nОценка: %lf\nРазница: %lf\nКоличество значимых слагаемых: %d\n", secis, 1.0/cos(x), fabs(secis - (1.0/cos(x))), sl);
                    break;
                }
                default:
                    printf("Ошибка ввода!\n");
                    exit(1);
            }
            break;
        case 2:
            printf("Выбор функции:\n 1.sin(x)\n 2.cos(x)\n 3.exp(x)\n 4.sec(x)\n");
            scan_int(&func);
            printf("Задайте точку x, в которой необходимо вычислить значение:\n");
            scan_double(&x);
            printf("Задайте число экспериментов (от 1 до 25):\n");
            scan_int(&n);
            if (n<1 || n>25) {
                printf("Ошибка ввода!\n");
                exit(1);
            }
            switch (func) {
                case 1:
                    printf("Эталонное значение: %lf\n", sin(x));
                    printf("N   Оценка   Разница\n");
                    for (int i = 1; i<=n; i++) {
                        printf("%d   ", i);
                        printf("%lf   ", tayler_sin(x, i, 0.0, 0));
                        printf("%lf\n", fabs(tayler_sin(x, i, 0.0, 0)-sin(x)));
                    }
                    break;
                case 2:
                    printf("Эталонное значение: %lf\n", cos(x));
                    printf("N   Оценка  Разница\n");
                    for (int i = 1; i<=n; i++) {
                        printf("%d   ", i);
                        printf("%lf   ", tayler_cos(x, i, 0.0, 0));
                        printf("%lf\n", fabs(tayler_cos(x, i, 0.0, 0)-cos(x)));
                    }
                    break;
                case 3:
                    printf("Эталонное значение: %lf\n", exp(x));
                    printf("N   Оценка  Разница\n");
                    for (int i = 1; i<=n; i++) {
                        printf("%d   ", i);
                        printf("%lf   ", tayler_exp(x, i, 0.0, 0));
                        printf("%lf\n", fabs(tayler_exp(x, i, 0.0, 0)-exp(x)));
                    }
                    break;
                case 4:
                    printf("Эталонное значение: %lf\n", 1/cos(x));
                    printf("N   Оценка  Разница\n");
                    for (int i = 1; i<=n; i++) {
                        printf("%d   ", i);
                        printf("%lf   ", tayler_sec(x, i, 0.0, 0));
                        printf("%lf\n", fabs(tayler_sec(x, i, 0.0, 0)-(1/cos(x))));
                    }
                    break;
                default:
                    printf("Ошибка ввода!\n");
                    exit(1);
            }
            break;
        default:
            printf("Ошибка ввода!\n");
            exit(1);
            break;
    }
}
