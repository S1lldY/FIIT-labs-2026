#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(double *a, double *b)
{
    double temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(double *a, int n)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1])
                swap(&a[j], &a[j + 1]);
        }
    }
}

void vstavkaSort(double *a, int n)
{
    for (int i = 1; i < n; i++) {
        int k = i;

        for (int j = i - 1; j >= 0; j--) {
            if (a[k] < a[j]) {
                swap(&a[k], &a[j]);
                k--;
            } else {
                break;
            }
        }
    }
}



void merge(double *a, double *b,
           int n, int m, double *c)
{
    int j = 0;
    int k = 0;

    for (int i = 0; i < n + m; i++) {
        if (j == n) {
            c[i] = b[k++];
        } else if (k == m) {
            c[i] = a[j++];
        } else {
            if (a[j] < b[k])
                c[i] = a[j++];
            else
                c[i] = b[k++];
        }
    }
}

void mergeSort(double *a, int n, double *b)
{
    if (n == 1)
        return;

    mergeSort(&a[0], n / 2, &b[0]);
    mergeSort(&a[n / 2], n - n / 2, &b[n / 2]);

    merge(&a[0], &a[n / 2], n / 2, n - n / 2, &b[0]);

    for (int i = 0; i < n; i++)
        a[i] = b[i];
}



double get_max(double *mas, int n)
{
    double max = mas[0];

    for (int i = 1; i < n; i++) {
        if (mas[i] > max)
            max = mas[i];
    }

    return max;
}

void CountingSort(double *mas, int n, unsigned int div)
{
    unsigned int count[10] = {0};
    double *output = malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        unsigned int chislo = (unsigned int)(mas[i] * 100.0 + 0.5);
        unsigned int digit = (chislo / div) % 10;
        count[digit]++;
    }

    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (int i = n - 1; i >= 0; i--) {
        unsigned int chislo = (unsigned int)(mas[i] * 100.0 + 0.5);
        unsigned int digit = (chislo / div) % 10;
        output[count[digit] - 1] = mas[i];
        count[digit]--;
    }

    for (int i = 0; i < n; i++)
        mas[i] = output[i];

    free(output);
}

void RadixSort(double *mas, int n)
{
    unsigned int max = (unsigned int)(get_max(mas, n) * 100.0 + 0.5);


    for (unsigned int div = 1; max / div > 0; div *= 10) {
        CountingSort(mas, n, div);
    }
}

int main(void) {
    int choice;
    int n;
    clock_t start;
    clock_t end;
    double sort_time;
    double bubble_time;

    printf("\nВыберите сортировку:\n");
    printf("1 — вставками\n");
    printf("2 — MergeSort\n");
    printf("3 — RadixSort\n\n");
    scanf("%d", &choice);

    printf("Введите длину массива: ");
    scanf("%d", &n);

    for (int k = 1; k <= 4; k *= 2) {
        int m = n * k;

        double *a = malloc(m * sizeof(unsigned int));
        double *c = malloc(m * sizeof(unsigned int));

        for (int i = 0; i < m; i++) {
            a[i] = (rand() % 10000) / 100.0;
            c[i] = a[i];
        }

        start = clock();
        bubbleSort(c, m);
        end = clock();

        bubble_time = (double)(end - start) / CLOCKS_PER_SEC;

        switch (choice) {
            case 1: {
                start = clock();
                vstavkaSort(a, m);
                end = clock();
                break;
            }

            case 2: {
                double *b = malloc(m * sizeof(unsigned int));

                start = clock();
                mergeSort(a, m, b);
                end = clock();

                free(b);
                break;
            }

            case 3: {
                start = clock();
                RadixSort(a, m);
                end = clock();
                break;
            }

            default:
                free(a);
                free(c);
                return 0;
        }

        sort_time = (double)(end - start) / CLOCKS_PER_SEC;

        printf("\nКоличество элементов: %d\n", m);
        printf("Выбранная сортировка: %.6f секунд\n", sort_time);
        printf("Сортировка пузырьком: %.6f секунд\n", bubble_time);
        printf("Разница: %.6f секунд\n", bubble_time - sort_time);

        free(a);
        free(c);
    }

    return 0;
}
