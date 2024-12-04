#include <stdio.h>
#include <unistd.h>
#include "Praktikum_2.h"

int main(){
    if (springer(0,0,1)==0){
        printf("Es wurde eine Loesung in %ld Schritte gefunden \n", totalTimesCalled);
    }else{
        printf("Es konnte keine Loesung gefunden werden. Es wurden %ld Schritte ausgefuehrt \n", totalTimesCalled);
    }
}

int springer ( int zeile, int spalte,  int num){
    totalTimesCalled++;
    // Logausgabe alle 30000000 Aufrufe
    if(totalTimesCalled%30000000==0)
        printf("Spruenge bis jetzt: %ld \n", totalTimesCalled);

    // Überprüfen, ob die Position auf dem Schachbrett liegt
    if(schachbrett[zeile][spalte] >= 1)
        return -1;

    // Überprüfen, ob alle Felder besucht wurden
    if(num==hoehe*breite){
        printSchachbrett(zeile, spalte);
        // Animation des Springers für die gefundene Lösung
        //animateSpringer();
        return 0;
    }

    // Setze die Position auf dem Schachbrett
    schachbrett[zeile][spalte] = num;
    zuege[num] = zeile*spalte+spalte; // Speichere den Spielzug

    // Rekursiver Aufruf für alle möglichen Spielzüge
    if(zeile+2 <= (hoehe-1) && spalte+1 <= (breite-1)){
        if(springer(zeile+2, spalte+1, num+1)==0) return 0;
    }

    if(zeile+1 <= (hoehe-1) && spalte+2 <= (breite-1)){
        if(springer(zeile+1, spalte+2, num+1)==0) return 0;
    }

    if(zeile-1 >= 0 && spalte+2 <= (breite-1)){
        if(springer(zeile-1, spalte+2, num+1)==0) return 0;
    }

    if(zeile-2 >= 0 && spalte+1 <= (breite-1)){
        if(springer(zeile-2, spalte+1, num+1)==0) return 0;
    }

    if(zeile-2 >= 0 && spalte-1 >= 0){
        if(springer(zeile-2, spalte-1, num+1)==0) return 0;
    }

    if(zeile-1 >= 0 && spalte-2 >= 0){
        if(springer(zeile-1, spalte-2, num+1)==0) return 0;
    }

    if(zeile+1 <= (hoehe-1) && spalte-2 >= 0){
        if(springer(zeile+1, spalte-2, num+1)==0) return 0;
    }

    if(zeile+2 <= (hoehe-1) && spalte-1 >= 0){
        if(springer(zeile+2, spalte-1, num+1)==0) return 0;
    }
    // Rückgängig machen, wenn keine Lösung gefunden wurde
    schachbrett[zeile][spalte] = 0;

    // Rückgabe -1, wenn keine Lösung gefunden wurde
    return -1;
}

void printSchachbrett(int zeile, int spalte){
    printf("\n");
    for (int i = 0; i < hoehe; i++){
        for (int j = 0; j < breite; j++){
            if(i==zeile && j == spalte){
                printf("S  ");
            }else {
                if(schachbrett[i][j]>9) {
                    printf("%d ", schachbrett[i][j]);
                }else{
                    printf("%d  ", schachbrett[i][j]);
                }
            }
        }
        printf("\n");
    }
    printf("\n");
    printf("\n");
}

void animateSpringer(){
    for(int i = 0; i<hoehe;i++){
        for(int j = 0; j<breite; j++) {
            schachbrett[i][j] = 0;
        }
    }
    for(int zug=0; zug<hoehe*breite;zug++){
        sleep(1);
        int feld = zuege[zug];
        int spalte = feld%breite-1;
        int zeile = (feld-spalte)/hoehe;
        for(int zZeile=0; zZeile<feld; zZeile=zZeile+breite){
            zeile = zZeile;
        }
        spalte=feld-zeile*breite;
        schachbrett[zeile][spalte]= zug;
        printSchachbrett(zeile,spalte);
    }
}
