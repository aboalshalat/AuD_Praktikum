#include "Praktikum_3.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Konstanten
#define size 200000 // Größe des Arrays (wie in der Aufgabenstellung gefordert)
#define measure_time 3 // Anzahl der Wiederholungen für die Zeitmessung
#define function_count 6 // Anzahl der Sortierfunktionen

// Datenstruktur für die Ergebnisse der Messungen
struct measurement {
    char function_name[50]; // Name der Sortierfunktion
    clock_t sorted_average; // Durchschnittszeit für sortierte Daten
    clock_t reverse_sorted_average; // Durchschnittszeit für umgekehrt sortierte Daten
    clock_t random_sorted_average; // Durchschnittszeit für zufällige Daten
    clock_t sorted_time[measure_time]; // Einzelmessungen für sortierte Daten
    clock_t reverse_sorted_time[measure_time]; // Einzelmessungen für umgekehrt sortierte Daten
    clock_t random_time[measure_time]; // Einzelmessungen für zufällige Daten
};

// Globale Variablen zur Speicherung der Testdaten
struct measurement measurements[function_count];
int sorted[size], reverse_sorted[size], random_sorted[size];

// Funktionen zur Initialisierung der Arrays

/**
 * Füllt das Array `sorted` mit aufsteigend sortierten Zahlen (1 bis size).
 */
void sorted_insert() {
    for (int i = 0; i < size; i++) {
        sorted[i] = i;
    }
}

/**
 * Füllt das Array `reverse_sorted` mit absteigend sortierten Zahlen (size bis 1).
 */
void reverse_insert() {
    for (int i = 0; i < size; i++) {
        reverse_sorted[i] = size - i;
    }
}

/**
 * Füllt das Array `random_sorted` mit zufälligen Zahlen im Bereich 0 bis size.
 */
void random_insert() {
    for (int i = 0; i < size; i++) {
        random_sorted[i] = rand() % size;
    }
}

// Implementierung der Sortieralgorithmen

/**
 * Selection Sort:
 * Laufzeit: O(n^2)
 * Vorteile: wenige Vertauschungsschritte, gut für große Elemente.
 */
void selection(int a[], int N) {
    int i, j, min, t;
    for (i = 1; i < N; i++) {
        min = i;
        for (j = i + 1; j <= N; j++)
            if (a[j] < a[min]) min = j;
        t = a[min]; a[min] = a[i]; a[i] = t;
    }
}

/**
 * Insertion Sort:
 * Laufzeit: O(n^2), Best Case O(n).
 * Stabiler Algorithmus, gut für fast sortierte Listen.
 */
void insertion(int a[], int N) {
    int i, j, v;
    for (i = 2; i <= N; i++) {
        v = a[i];
        j = i;
        while (a[j - 1] > v) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = v;
    }
}

/**
 * Shellsort:
 * Laufzeit: O(n log^2 n).
 * Verbesserung von Insertion Sort für größere Datenmengen.
 */
void shellsort(int a[], int N) {
    int i, j, h, v;
    for (h = 1; h <= N / 3; h = 3 * h + 1);
    for (; h > 0; h /= 3)
        for (i = h + 1; i <= N; i++) {
            v = a[i];
            j = i;
            while (j > h && a[j - h] > v) {
                a[j] = a[j - h];
                j -= h;
            }
            a[j] = v;
        }
}

/**
 * Quicksort:
 * Laufzeit: Durchschnitt O(n log n), Worst Case O(n^2).
 * Naive Implementierung ohne Pivot-Optimierung.
 */
void quicksort(int a[], int l, int r) {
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

/**
 * Wrapper für Quicksort:
 * Erlaubt direkten Aufruf ohne Start- und Endpositionen.
 */
void quicksort_wrapper(int a[], int N) {
    quicksort(a, 0, N - 1);
}

// Funktion zur Messung der Laufzeit einer Sortierfunktion

/**
 * Führt die Sortierfunktion auf drei Datenarten aus und misst die Zeit.
 */
struct measurement get_measurement(char *function_name, void (*f)(int a[], int n)) {
    struct measurement m = {0};
    strncpy(m.function_name, function_name, sizeof(m.function_name) - 1);
    m.function_name[sizeof(m.function_name) - 1] = '\0';

    clock_t start, end;

    // Messung für sortierte Daten
    for (int i = 0; i < measure_time; i++) {
        sorted_insert();
        start = clock();
        f(sorted, size);
        end = clock() - start;
        m.sorted_time[i] = end;
    }
    m.sorted_average = m.sorted_time[0] / measure_time;

    // Messung für umgekehrt sortierte Daten
    for (int i = 0; i < measure_time; i++) {
        reverse_insert();
        start = clock();
        f(reverse_sorted, size);
        end = clock() - start;
        m.reverse_sorted_time[i] = end;
    }
    m.reverse_sorted_average = m.reverse_sorted_time[0] / measure_time;

    // Messung für zufällige Daten
    for (int i = 0; i < measure_time; i++) {
        random_insert();
        start = clock();
        f(random_sorted, size);
        end = clock() - start;
        m.random_time[i] = end;
    }
    m.random_sorted_average = m.random_time[0] / measure_time;

    return m;
}

// Hauptprogramm zur Durchführung der Messungen

int main() {
    srand(time(NULL)); // Initialisierung des Zufallszahlengenerators

    // Sortierfunktionen und ihre Namen
    char *function_names[] = {"Selection Sort", "Insertion Sort", "Shellsort", "Quicksort"};
    void (*functions[])(int a[], int n) = {selection, insertion, shellsort, quicksort_wrapper};

    // Durchführung der Messungen
    for (int i = 0; i < function_count; i++) {
        measurements[i] = get_measurement(function_names[i], functions[i]);
        printf("Function: %s\nSorted: %lu, Reverse: %lu, Random: %lu\n",
               measurements[i].function_name,
               measurements[i].sorted_average,
               measurements[i].reverse_sorted_average,
               measurements[i].random_sorted_average);
    }

    return 0;
}
