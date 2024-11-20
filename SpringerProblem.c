#include <stdio.h>
#include <unistd.h>

#define hoehe 8
#define breite 8
long totalTimesCalled = 0;

int schachbrett[hoehe][breite];
int zuege[hoehe*breite];

int springer ( int zeile, int spalte, int num);
void printSchachbrett(int zeile, int spalte);
void animateSpringer();

int main(){
    if (springer(0,3,1)==0){
        printf("Es wurde eine Lösung in %ld Schritte gefunden \n", totalTimesCalled);
    }else{
        printf("Es konnte keine Lösung gefunden werden. Es wurden %ld Schritte ausgeführt \n", totalTimesCalled);
    }
}

int springer ( int zeile, int spalte,  int num){
    totalTimesCalled++;
    if(totalTimesCalled%30000000==0) printf("Sprünge bis jetzt: %ld \n", totalTimesCalled);

    if(schachbrett[zeile][spalte] >= 1)return -1;

    if(num>=63){
        //printSchachbrett(zeile, spalte);
        //return 1;
    }

    //printSchachbrett(zeile, spalte);

    schachbrett[zeile][spalte] = num;
    zuege[num] = zeile*spalte+spalte;

    if(num==hoehe*breite){
        printSchachbrett(zeile, spalte);
        //animateSpringer();
        return 0;
    }
    //rufe springer erneut auf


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

    schachbrett[zeile][spalte] = 0;

    return -1;
}

void printSchachbrett(int zeile, int spalte){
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
