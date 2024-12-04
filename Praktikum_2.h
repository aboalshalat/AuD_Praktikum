#include <stdio.h>
#include <stdlib.h>

// höhe und Bereit des Schachbretts
#define hoehe 8
#define breite 8

// Globale Variable
long totalTimesCalled = 0; // Zählt die Anzahl der Rekursionen
int schachbrett[hoehe][breite]; // 2D Array für das Schachbrett
int zuege[hoehe*breite]; // Array zur Speicherung der Spielzugverfolgung in Reihenfolge

int springer ( int zeile, int spalte, int num);
void printSchachbrett(int zeile, int spalte);
void animateSpringer();
