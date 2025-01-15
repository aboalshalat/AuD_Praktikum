//
// Created by amera on 15.01.2025.
//

#include "Praktikum_5.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define q 33554393
#define d 32


int skip[26] = {0};

/**
 * @param a ein Buchstabe.
 * @return bestimmt den Index eines Buchstabens nicht case sensitve z.B. A = 0, a =0, z = 25, Z = 25
 */
int index_s(char a) {
    if (a >= 'a' && a <= 'z') {
        return a - 'a';
    }
    if (a >= 'A' && a <= 'Z') {
        return a - 'A';
    }
    perror("Error Illeal Character");
    exit(-1);
}

/**
 * @param p initalisiert das wort nach dem gesucht wird.
 * Beispiel:
 * SKIP
 * S = 4, K = 3, I = 2, P = 1, Sonst 5
 */
void initskip(char *p) {
    int len = strlen(p);
    for (int i = 0; i < len; i++) {
        skip[index_s(p[i])] = len - i - 1; // Abstand von rechts
    }
    for (int i = 0; i < 26; i++) {
        if (skip[i] == 0) {
            skip[i] = len; // Standardwert, wenn Buchstabe nicht im Suchwort
        }
    }
}

int mischarsearch(char *p, char *a) {
    int i, j, t, M = strlen(p), N = strlen(a);
    initskip(p); // Initialisiere Skip-Tabelle
    for (i = M - 1, j = M - 1; j >= 0; i--, j--)
        while (a[i] != p[j]) { // Vergleich von Zeichen
            t = skip[index_s(a[i])]; // Errechne Sprungweite
            i += (M - j > t) ? M - j : t; // Springer
            /* Springe um skip, mindestens aber um 1 nach rechts */
            if (i >= N) return N;
            j = M - 1; /* Setze Musterzeiger ganz nach rechts */
        }
    return i;
}

int rksearch(char *p, char *a) {
    int i, dM = 1, h1 = 0, h2 = 0, M = strlen(p), N = strlen(a);
    for (i = 1; i < M; i++) dM = (d * dM) % q;
    for (i = 0; i < M; i++) {
        h1 = (h1 * d + index_s(p[i])) % q;
        h2 = (h2 * d + index_s(a[i])) % q;
    }
    for (i = 0; h1 != h2; i++) {
        h2 = (h2 + d * q - index_s(a[i]) * dM) % q;
        /* Summand d*q zur Sicherstellung, dass h2 > 0 */
        h2 = (h2 * d + index_s(a[i + M])) % q;
        if (i > N - M) return N;
    }
    return i;
}

int main(void) {
    int v = rksearch("Hallo", "HalloHalloHallo");
    printf("\n%d\n", v);
}