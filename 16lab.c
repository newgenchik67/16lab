#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <math.h>

#define MAX_ROWS 30
#define MAX_COLS 30
#define MODE_MANUAL 1
#define MODE_RANDOM 2
#define RAND_MIN_TENTHS -100
#define RAND_RANGE_TENTHS 201
#define TENTHS_DIVISOR 10.0
#define EPS 1e-9

void print_matrix(double a[][MAX_COLS], int n, int m);
void find_max_sum_columns(double a[][MAX_COLS], int n, int m, int max_cols[], int* max_count, double* max_sum);
int main(void) {
    double a[MAX_ROWS][MAX_COLS];
    int max_cols[MAX_COLS];
    int n;
    int m;
    int mode;
    int i;
    int j;
    int max_count;
    double max_sum;
    setlocale(LC_CTYPE, "RUS");
    printf("Анализ данных:\n");
    printf("Введите количество строк n (от 1 до %d): ", MAX_ROWS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_ROWS) {
        printf("Ошибка ввода: некорректное количество строк.\n");
        return 1;
    }
    printf("Введите количество столбцов m (от 1 до %d): ", MAX_COLS);
    if (scanf("%d", &m) != 1 || m < 1 || m > MAX_COLS) {
        printf("Ошибка ввода: некорректное количество столбцов.\n");
        return 1;
    }
    printf("\nВыберите способ заполнения матрицы:\n");
    printf("%d - ручной ввод\n", MODE_MANUAL);
    printf("%d - случайные числа\n", MODE_RANDOM);
    printf("Ваш выбор: ");
    if (scanf("%d", &mode) != 1 || (mode != MODE_MANUAL && mode != MODE_RANDOM)) {
        printf("Ошибка ввода: некорректный режим.\n");
        return 1;
    }
    if (mode == MODE_MANUAL) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                printf("A[%d][%d] = ", i, j);
                if (scanf("%lf", &a[i][j]) != 1) {
                    printf("Ошибка ввода: ожидалось вещественное число.\n");
                    return 1;
                }
            }
        }
    }
    else {
        srand((unsigned int)time(NULL));
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                a[i][j] = (RAND_MIN_TENTHS + rand() % RAND_RANGE_TENTHS) / TENTHS_DIVISOR;
            }
        }
    }
    printf("\nМатрица A (%d x %d):\n", n, m);
    print_matrix(a, n, m);
    find_max_sum_columns(a, n, m, max_cols, &max_count, &max_sum);
    printf("\nМаксимальная сумма элементов в столбце: %.2f\n", max_sum);
    printf("Количество столбцов с максимальной суммой: %d\n", max_count);
    printf("Индексы столбцов (0-based): ");
    for (j = 0; j < max_count; j++) {
        printf("%d%s", max_cols[j], (j + 1 < max_count) ? ", " : "\n");
    }

    return 0;
}
void print_matrix(double a[][MAX_COLS], int n, int m) {
    int i;
    int j;
    printf("      ");
    for (j = 0; j < m; j++) {
        printf("%8d", j);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("[%2d]  ", i);
        for (j = 0; j < m; j++) {
            printf("%8.2f", a[i][j]);
        }
        printf("\n");
    }
}
void find_max_sum_columns(double a[][MAX_COLS], int n, int m, int max_cols[], int* max_count, double* max_sum) {
    int i;
    int j;
    double col_sum;
    *max_count = 0;
    *max_sum = 0.0;
    for (j = 0; j < m; j++) {
        col_sum = 0.0;
        for (i = 0; i < n; i++) {
            col_sum += a[i][j];
        }

        if (j == 0 || col_sum > *max_sum + EPS) {
            *max_sum = col_sum;
            max_cols[0] = j;
            *max_count = 1;
        }
        else if (fabs(col_sum - *max_sum) <= EPS) {
            max_cols[*max_count] = j;
            (*max_count)++;
        }
    }
}