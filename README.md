# Домашнее задание к работе 16 (Вариант 7)

## Условие задачи

Дана вещественная матрица размером `n × m`.  
Переставляя её строки и столбцы, добиться того, чтобы наибольший элемент (или один из них) оказался в верхнем левом углу.

---

## 1. Алгоритм и блок-схема

### Алгоритм
1. Начало.
2. Ввести размеры матрицы `n` и `m` и проверить выполнение условий `1 <= n <= MAX_N` и `1 <= m <= MAX_M` (`MAX_N = 50`, `MAX_M = 50`). Если размеры некорректны — вывести сообщение об ошибке и завершить программу.
3. Заполнить статический двумерный массив `a[MAX_N][MAX_M]` размером `n × m` случайными вещественными числами в диапазоне `[-10.0; 10.0]` (`fill_matrix`).
4. Вывести исходную матрицу `a` на экран (`print_matrix`).
5. Найти индексы `(max_i, max_j)` максимального элемента матрицы полным перебором элементов (`find_max_pos`).
6. Вывести значение максимального элемента и его исходные индексы `(max_i, max_j)`.
7. Если `max_i != 0`, переставить местами строку `0` и строку `max_i` (`swap_rows`).
8. Если `max_j != 0`, переставить местами столбец `0` и столбец `max_j` (`swap_cols`). После обмена строк и столбцов максимальный элемент оказывается в позиции `a[0][0]`.
9. Вывести итоговую матрицу `a` на экран (`print_matrix`).
10. Конец.

### Блок-схема

![Блок-схема](Lab16_AlgSchema.png)

---

## 2. Реализация программы

Файл: `dz16/main.c`

```c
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
```

---

## 3. Результаты работы программы

```text
Введите количество строк n (1..50): 4
Введите количество столбцов m (1..50): 5

Исходная матрица (4 x 5):
  -9.70  -1.20  -4.40   2.90  -1.20
  -9.40  -6.00   6.50   0.40  -8.60
   7.90  -2.60  -7.40   3.30  -7.90
   7.60   9.50   6.70   8.50   7.10

Максимальный элемент: 9.50 (индексы: строка 3, столбец 1)

Матрица после перемещения максимума в левый верхний угол:
   9.50   7.60   6.70   8.50   7.10
  -6.00  -9.40   6.50   0.40  -8.60
  -2.60   7.90  -7.40   3.30  -7.90
  -1.20  -9.70  -4.40   2.90  -1.20
```

---

## 4. Информация о разработчике

- **ФИО:** Губский Данил Максимович
- **Группа:** бОТИ-261
