////

#include "Praktikum_3.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define size  200000
#define measure_time 1
#define function_count 6
struct measurement {
    char function_name[50];
    clock_t sorted_average;
    clock_t reverse_sorted_average;
    clock_t random_sorted_average;
    clock_t sorted_time[measure_time];
    clock_t reverse_sorted_time[measure_time];
    clock_t random_time[measure_time];
};
struct measurement measurements[function_count];

int sorted[size], reverse_sorted[size], random_sorted[size];



void sorted_insert() {
    for (int i = 0; i < size; i++) {
        sorted[i] = i;
    }
}
void reverse_insert() {
    for (int i = 0; i < size; i++) {
        reverse_sorted[i] = size - i;
    }
}

void random_insert() {
    for (int i = 0; i < size; i++) {
        random_sorted[i] = rand() % size;
    }
}

/**
 * Laufzeit n^2
 * @param a array.
 * @param N größe des Arrays.
 * Vorteile: wenige Vertauschungsschritte maximal n
 * gut für große Elemente
 */
void selection (int a[], int N)
{
    int i, j, min, t;
    for (i = 1; i < N; i++)
    {
        min = i;
        for (j = i + 1; j <= N; j++)
            if (a[j] < a[min]) min = j;
        t = a[min]; a[min] = a[i]; a[i] = t;
    }
}

/**
 * Stabiler Sortier Algorithmus
 * Average O(n^2) - Best Case O(n), worst o(n^2)
 * Best Case, wenn die Liste vollständig oder fast vollständig sortiert ist.
 * Worst Case, wenn die Liste falsch herum sortiert ist.
 * @param a Array.
 * @param N Length of the Array.
 */
void insertion (int a[], int N)
{
    int i, j, v;
    for (i = 2; i <= N; i++)
    {
        v = a[i]; j = i;
        while (a[j-1] > v)
        {a[j] = a[j-1]; j--;}
        a[j] = v;
    }
}

void shellsort (int a[], int N)
{
    int i, j, h, v;
    for (h = 1; h <= N/3; h = 3*h + 1) ;
    for ( ; h > 0; h /= 3)
        for (i = h + 1; i <= N; i++)
        {
            v = a[i]; j = i;
            while (j > h && a[j-h] > v)
            { a[j] = a[j-h]; j -= h;}
            a[j] = v;
        }
}


void upheap (int a[], int k)
{
    int v;

    v = a[k]; a[0] = INT_MAX;
    while (a[k/2] <= v)
    { a[k] = a[k/2]; k = k/2; }
    a[k] = v;
}

void insert (int a[], int N ,int v)
{
    a[++N] = v;
    upheap (a, N);
}

void downheap (int a[], int N, int k)
{
    int j, v;

    v = a[k];
    while (k <= N/2)
    {
        j = k+k;
        if (j < N && a[j] < a[j+1]) j++;
        if (v >= a[j]) break;
        a[k] = a[j]; k = j;
    }
    a[k] = v;
}

int remove_ (int a[], int N)
{
    int v = a[1];

    a[1] = a[N--];
    downheap (a, N,1);
    return v;
}


void heapsort_ (int a[], int N)
{
    int k, t;

    for (k = N/2; k >= 1; k--) downheap (a, N, k);
    while (N > 1)
    {
        t = a[1]; a[1] = a[N]; a[N] = t;
        downheap (a, --N, 1);
    }
}

int b[size];

void mergesort_vorlesung (int a[], int l, int r)
{
    int i, j, k, m;

    if (r > l)
    {
        m = (r + l)/2;
        mergesort_vorlesung (a, l, m);
        mergesort_vorlesung (a, m+1, r);
        for (i = m+1; i > l; i--) b[i-1] = a[i-1];
        for (j = m; j < r; j++) b[r+m-j] = a[j+1];
        for (k = l; k <= r; k++)
            a[k] = (b[i] < b[j])? b[i++] : b[j--];
    }
}

void mergesort_(int a[], int N) {
    mergesort_vorlesung (a, 1, N);
}

/**
 * QuickSort ist nicht Stabil, rkusiv.
 * Hat eine Laufzeit avg. O(n log n), best O(n log n), O(n^2).
 * Worst Case das neue Pivot Element ist das letzte Element.
 * Optimierungsmöglickeit Median als Pivot Element.
 *
 *
 * @param a Array
 * @param l left Side
 * @param r Right Side
 */

void quicksort (int a[], int l, int r)
{
    int v, i, j, t;
    if (r > l) {
        v = a[r];
        i = l - 1;
        j = r;
        for (;;) {
            while (a[++i] < v);
            while (a[--j] > v);
            if (i >= j) break;
            t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
        t = a[i];
        a[i] = a[r];
        a[r] = t;
        quicksort(a, l, i - 1);
        quicksort(a, i + 1, r);
    }
}
void quicksort_wrapper(int a[], int N) {
    quicksort (a, 0, N-1);
}

struct measurement get_measurement(char *function_name, void (*f)(int a[], int n)) {
    struct measurement* m = calloc(1,sizeof(struct measurement));
    clock_t start, end;
    clock_t average = 0;
    for (int i = 0; i < measure_time; i++) {
        sorted_insert();
        start = clock();
        f(sorted, size);
        end = clock() - start;

        average += end;
        m->sorted_time[i] = end;
    }
    m->sorted_average = average / measure_time;
    average = 0;
    for (int i = 0; i < measure_time; i++) {
        reverse_insert();
        start = clock();
        f(reverse_sorted, size);
        end = clock() - start;
        average += end;
        m->reverse_sorted_time[i] = end;
    }
    m->reverse_sorted_average = average / measure_time;
    average = 0;
    for (int i = 0; i < measure_time; i++) {
        random_insert();
        start = clock();
        f(random_sorted, size);
        end = clock() - start;
        average += end;
        m->random_time[i] = end;
    }
    m->random_sorted_average = average / measure_time;
    strncpy(m->function_name, function_name, sizeof(m->function_name) - 1);
    m->function_name[sizeof(m->function_name) - 1] = '\0';
    return *m;
}
void print_measurement(struct measurement* m) {
    printf("Function name: %s\n", m->function_name);
    for (int i = 0; i < measure_time; i++) {
        printf("%lu %lu %lu\n",m->sorted_time[i], m->reverse_sorted_time[i], m->random_time[i]);
    }
    //printf("%s %lu %lu %lu \n","a:",m->sorted_average, m->reverse_sorted_average, m->random_sorted_average);
}

void list_measurements(struct measurement m[]) {
    for (int i = 0; i < function_count; i++) {
        print_measurement(&m[i]);
    }
}


int main() {
    srand(time(NULL));
    struct measurement *measurements = calloc(function_count, sizeof(struct measurement));
   // char* function_name[30] = {"selection_sort\0","insertion\0", "shellsort\0", "quicksort\0", "Heapsort\0", "Mergesort\0"};
   // void  (*f[function_count])(int a[], int n) ={selection, insertion, shellsort, quicksort_wrapper, heapsort_, mergesort_};
    char* function_name[30] = {"insertion\0"};
    void  (*f[function_count])(int a[], int n) ={insertion};
    printf("Sorted, Inveerse, Random\n");
    for (int i = 0; i < function_count; i++) {
        measurements[i] = get_measurement(function_name[i], f[i]);
        print_measurement(&measurements[i]);
    }
}
