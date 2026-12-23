#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_N 50
#define MAX_M 50

void fill_matrix(double a[][MAX_M], int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            a[i][j] = (-100 + rand() % 201) / 10.0;
        }
    }
}

void print_matrix(const double a[][MAX_M], int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%7.2f", a[i][j]);
        }
        printf("\n");
    }
}

void find_max_pos(const double a[][MAX_M], int n, int m, int* max_i, int* max_j) {
    *max_i = 0;
    *max_j = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a[i][j] > a[*max_i][*max_j]) {
                *max_i = i;
                *max_j = j;
            }
        }
    }
}

void swap_rows(double a[][MAX_M], int m, int r1, int r2) {
    if (r1 == r2) {
        return;
    }
    for (int j = 0; j < m; j++) {
        double tmp = a[r1][j];
        a[r1][j] = a[r2][j];
        a[r2][j] = tmp;
    }
}

void swap_cols(double a[][MAX_M], int n, int c1, int c2) {
    if (c1 == c2) {
        return;
    }
    for (int i = 0; i < n; i++) {
        double tmp = a[i][c1];
        a[i][c1] = a[i][c2];
        a[i][c2] = tmp;
    }
}

int main(void) {
    double a[MAX_N][MAX_M];
    int n, m;
    int max_i, max_j;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_ALL, ".UTF8");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned int)time(NULL));

    printf("Введите количество строк n (1..%d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("Ошибка: некорректное количество строк.\n");
        return 1;
    }

    printf("Введите количество столбцов m (1..%d): ", MAX_M);
    if (scanf("%d", &m) != 1 || m < 1 || m > MAX_M) {
        printf("Ошибка: некорректное количество столбцов.\n");
        return 1;
    }

    fill_matrix(a, n, m);

    printf("\nИсходная матрица (%d x %d):\n", n, m);
    print_matrix(a, n, m);

    find_max_pos(a, n, m, &max_i, &max_j);
    printf("\nМаксимальный элемент: %.2f (индексы: строка %d, столбец %d)\n",
           a[max_i][max_j], max_i, max_j);

    swap_rows(a, m, 0, max_i);
    swap_cols(a, n, 0, max_j);

    printf("\nМатрица после перемещения максимума в левый верхний угол:\n");
    print_matrix(a, n, m);

    return 0;
}
