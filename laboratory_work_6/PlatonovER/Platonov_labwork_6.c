#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define e 2.71828182845904523536
#define pi 3.14159265358979323846

double taylor_sin(double x, int n, double eps, int *count) {
    double total = 0.0;
    double next = x;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        used = i;
        total += next;

        if (eps > 0.0 && fabs(next) < eps) {
            break;
        }

        next = (-next * x * x) / ((2.0 * i) * (2.0 * i + 1.0));
    }
    if (count != NULL) *count = used;
    return total;
}


double taylor_cos(double x, int n, double eps, int *count) {
    double total = 0.0;
    double next = 1;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        total += next;
        used = i;

        if (eps > 0.0 && fabs(next) < eps) {
            break;
        }

        next = (-next * x * x) / ((2.0 * i) * (2.0 * i - 1.0));
    }
    if (count != NULL) *count = used;
    return total;
}


double taylor_exp(double x, int n, double eps, int *count) {
    double total = 0.0;
    double next = 1;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        total += next;
        used = i;

        if (eps > 0.0 && fabs(next) < eps) {
            break;
        }

        next = (next * x) / i;
    }
    if (count != NULL) *count = used;
    return total;
}


double taylor_ln(double x, int n, double eps, int *count) {
    int k = 0;
    while (x > 2.0) {
        x /= e;
        k++;
    }
    while (x < 0.5) {
        x *= e;
        k--;
    }

    double y = (x - 1.0) / (x + 1.0);
    double total = 0.0;
    double next = y;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        total += next;
        used = i;

        if (eps > 0.0 && fabs(2.0 * next) < eps) {
            break;
        }

        next = ((next * y * y) * (2.0 * i - 1.0)) / (i * 2.0 + 1.0);
    }
    if (count != NULL) *count = used;
    return 2.0 * total + k;
}

int main(void) {
    int n;
    double x;
    int vibor;
    int mode;

    printf("\nВыберите режим:\n1. Однократный расчёт функции в заданной точке\n2. Серийный эксперимент\n\n");
    scanf("%i", &mode);

    printf("\nВыберите функцию, которую хотите рассмотреть:\n1. sin(x)\n2. cos(x)\n3. exp(x)\n4. ln(x)\n\n");
    scanf("%i", &vibor);

    if (vibor == 1 || vibor == 2) {
        printf("\nВведите угол x (в градусах):\n");
    } else if (vibor == 4) {
        printf("\nВведите точку х (x > 0):\n");
    } else {
        printf("\nВведите точку x:\n");
    }

    scanf("%lf", &x);

    if (vibor == 1 || vibor == 2) {
        x = x * pi / 180.0;
    }
    
    if (mode == 1) {
        double eps;
        int used = 0;
        
        printf("\nВведите точность вычисления (>= 0.000001):\n");
        scanf("%lf", &eps);

        printf("Введите число элементов ряда n (от 1 до 1000):\n");
        scanf("%i", &n);
        
        double tabl = 0.0;
        double otv = 0.0;

        switch (vibor) {
            case 1: tabl = sin(x); otv = taylor_sin(x, n, eps, &used); break;
            case 2: tabl = cos(x); otv = taylor_cos(x, n, eps, &used); break;
            case 3: tabl = exp(x); otv = taylor_exp(x, n, eps, &used); break;
            case 4: tabl = log(x); otv = taylor_ln(x, n, eps, &used); break;
        }

        double razn = fabs(otv - tabl);

        printf("\nРезультаты расчёта:\nЭталонное значение: %.15f\nВычисленная оценка: %.15f\nРазница с эталоном: %.15f\nКоличество слагаемых: %i\n", tabl, otv, razn, used);
    }


    if (mode == 2) {
        int nmax;

        printf("\nВведите число экспериментов NMax (от 1 до 25):\n");
        scanf("%i", &nmax);

        double tabl = 0.0;
        
        switch (vibor) {
            case 1: tabl = sin(x); break;
            case 2: tabl = cos(x); break;
            case 3: tabl = exp(x); break;
            case 4: tabl = log(x); break;
        }

        printf("\nЭталонное значение: %.15f\n\n", tabl);

        printf("\nКоличество слагаемых    Вычисленная оценка    Разница с эталоном\n");

        for (int j = 1; j <= nmax; j++) {
            double otv = 0.0;

            switch (vibor) {
                case 1: otv = taylor_sin(x, j, -1.0, NULL); break;
                case 2: otv = taylor_cos(x, j, -1.0, NULL); break;
                case 3: otv = taylor_exp(x, j, -1.0, NULL); break;
                case 4: otv = taylor_ln(x, j, -1.0, NULL);  break;
            }
            double razn = fabs(otv - tabl);
            printf("%i                       %.10f          %.10f\n", j, otv, razn);
        }
    }
    return 0;
}