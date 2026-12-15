#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#define N 100

double calc_y(double x);
double *full_elements(double *ptr_array, int n);
int put_elements(double *ptr_array, int n);
double *calc_elements(double *ptr_array, int n);
double sum_elements(double *ptr_array, int begin, int end);
int find_element(double *ptr_array, int n, double element);
int find_first_by_type(double *ptr_array, int n, int type);

int main()
{
    double array[N];
    int size;
    int begin, end;
    double target;
    int idx;
    int type;
    int pos;

    setlocale(LC_ALL, ".UTF8");

    printf("Введите размер массива (от 1 до %d) > ", N);
    scanf("%d", &size);

    if (size <= 0 || size > N)
    {
        printf("Ошибка: некорректный размер массива.\n");
        return 1;
    }

    full_elements(array, size);
    printf("Исходный массив:\n");
    put_elements(array, size);

    calc_elements(array, size);
    printf("\nПреобразованный массив (деление на 10 по вар. 5 лаб. 11):\n");
    put_elements(array, size);

    printf("Введите начальный и конечный индексы (от 0 до %d): ", size - 1);
    scanf("%d %d", &begin, &end);
    if (begin >= 0 && end < size && begin <= end)
    {
        printf("Сумма элементов с %d по %d: %.4lf\n", begin, end, sum_elements(array, begin, end));
    }
    else
    {
        printf("Ошибка: некорректный диапазон индексов.\n");
    }

    printf("\nВведите значение элемента для поиска: ");
    scanf("%lf", &target);
    idx = find_element(array, size, target);
    if (idx != -1)
    {
        printf("Элемент найден, его индекс: %d\n", idx);
    }
    else
    {
        printf("Элемент не найден (-1).\n");
    }

    printf("Выберите тип искомого элемента (1 - положительный, -1 - отрицательный, 0 - нулевой): ");
    scanf("%d", &type);
    pos = find_first_by_type(array, size, type);
    if (pos != -1)
    {
        printf("Порядковый номер первого такого элемента: %d (индекс %d, значение %.4lf)\n", pos, pos - 1, array[pos - 1]);
    }
    else
    {
        printf("Элемент выбранного типа в массиве не найден.\n");
    }

    return 0;
}

double calc_y(double x)
{
    double c = cos(x + 1.0);
    return x * x - c * c;
}

double *full_elements(double *ptr_array, int n)
{
    double a = 0.1, b = 2.2;
    double step = (n > 1) ? (b - a) / (n - 1) : 0.0;

    for (int i = 0; i < n; i++)
    {
        ptr_array[i] = calc_y(a + i * step);
    }
    return ptr_array;
}

int put_elements(double *ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("[%d] = %.4lf\n", i, ptr_array[i]);
    }
    return n;
}

double *calc_elements(double *ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        ptr_array[i] = ptr_array[i] / 10.0;
    }
    return ptr_array;
}

double sum_elements(double *ptr_array, int begin, int end)
{
    double sum = 0.0;
    for (int i = begin; i <= end; i++)
    {
        sum += ptr_array[i];
    }
    return sum;
}

int find_element(double *ptr_array, int n, double element)
{
    for (int i = 0; i < n; i++)
    {
        if (fabs(ptr_array[i] - element) < 1e-4)
        {
            return i;
        }
    }
    return -1;
}

int find_first_by_type(double *ptr_array, int n, int type)
{
    for (int i = 0; i < n; i++)
    {
        if (type > 0 && ptr_array[i] > 1e-9)
        {
            return i + 1;
        }
        if (type < 0 && ptr_array[i] < -1e-9)
        {
            return i + 1;
        }
        if (type == 0 && fabs(ptr_array[i]) <= 1e-9)
        {
            return i + 1;
        }
    }
    return -1;
}