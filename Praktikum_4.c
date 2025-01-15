//
// Created by amera on 15.01.2025.
//

#include "Praktikum_4.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 500
#define MAXMENUE 32

int anzahlKnoten = 1;
int anzahlElemente;

struct node4{
    int wert[3];
    struct node4 * ptr[4];
};
/**
 * Initialisiert die Struktur "node4"
 * Wirft eine Fehlermeldung, wenn es Probleme beim Speicher reservieren gab
 * @return temp (die neue Struktur)
 */
struct node4 *node4Init(){
    struct node4 *temp;
    temp = malloc(sizeof (struct node4));
    if(temp == NULL){
        printf("Fehler beim Speicher reservieren für Knoten!\n");
    }
    for(int i = 0; i < 4; i++){
        if(i != 3){
            temp->wert[i] = 0;
        }
        temp->ptr[i] = NULL;
    }
    return temp;
}

/**
 * checkPointer prüft, ob der übergebene Knoten ein Blatt ist.
 * @param toCheck
 * @return 0, wenn Knoten kein Blatt und 1, wenn Knoten ist ein Blatt.
 */
int checkPointer(struct node4 *toCheck){
    for(int i = 0; i < 4; i++){
        if(toCheck->ptr[i] != NULL){
            return 0;
        }
    }
    return 1;
}

/**
 * nodeSize gibt Dir die Anzahl der Werte des übergebenen Knotens zurück.
 * @param node
 * @return counter (Anzahl der Werte)
 */
int nodeSize(struct node4 *node){
    int counter = 0;
    for(int i = 0; i < 3; i++){
        if(node->wert[i] != '\0'){
            counter += 1;
        }
    }
    return counter;
}

/**
 * checkWay gibt Dir den passenden Pointer in Abhängigkeit des übergebenen Keys zurück.
 * @param toCheck
 * @param key
 * @return 0 für ersten Pointer, 1 für zweiten Pointer etc.
 */
int checkWay(struct node4 *toCheck, int key){
    if(nodeSize(toCheck) == 1){
        if(key <= toCheck->wert[0]){
            return 0;
        }else if(key > toCheck->wert[0]) {
            return 1;
        }
    }
    if(nodeSize(toCheck) == 2){
        if(key <= toCheck->wert[0]){
            return 0;
        }else if(key <= toCheck->wert[1] && key > toCheck->wert[0]) {
            return 1;
        }else if(key > toCheck->wert[1]){
            return 2;
        }
    }
    if(nodeSize(toCheck) == 3){
        if(key <= toCheck->wert[0]){
            return 0;
        }else if(key <= toCheck->wert[1] && key > toCheck->wert[0]) {
            return 1;
        }else if(key <= toCheck->wert[2] && key > toCheck->wert[1]){
            return 2;
        }else if(key > toCheck->wert[2]){
            return 3;
        }
    }
    return 0;
}

/**
 * elementEinfuegen fügt den Key in richtiger Reihenfolge in den übergebenen Knoten ein.
 * @param node
 * @param key
 */
int elementEinfuegen(struct node4 *node, int key){
    if(nodeSize(node) == 0){
        node->wert[0] = key;
        return 1;
    }else if(nodeSize(node) == 1){
        if(key <= node->wert[0]){
            node->wert[1] = node->wert[0];
            node->wert[0] = key;
            return 1;
        }else{
            node->wert[1] = key;
            return 2;
        }
    }else if(nodeSize(node) == 2){
        if(key <= node->wert[0]){
            node->wert[2] = node->wert[1];
            node->wert[1] = node->wert[0];
            node->wert[0] = key;
            return 1;
        }else if(key > node->wert[0] && key <= node->wert[1]){
            node->wert[2] = node->wert[1];
            node->wert[1] = key;
            return 2;
        }else if(key > node->wert[1]){
            node->wert[2] = key;
            return 3;
        }
    }
    return 0;
}

/**
 * toSplit splittet den übergebenen Knoten auf.
 * Unterteilt in 3 Szenarien:
 * 1: Wurzel muss gesplittet werden und Wurzel ist ein Blatt (erster Split)
 * 2: Die Wurzel muss gesplittet werden, aber Wurzel ist kein Blatt
 * 3: Der Knoten der gesplittet wird, ist nicht die Wurzel.
 * @param toSplit
 * @param beforeNode
 */
void splitNode(struct node4 *toSplit, struct node4 *beforeNode){
    struct node4 *new1, *new2;
    int helpus;
    if(beforeNode == NULL && (checkPointer(toSplit) == 1)){     //erster Split
        new1 = node4Init();
        new2 = node4Init();
        toSplit->ptr[0] = new1;
        new1->wert[0] = toSplit->wert[0];
        toSplit->wert[0] = 0;
        toSplit->ptr[1] = new2;
        new2->wert[0] = toSplit->wert[2]; toSplit->wert[2] = 0;
        toSplit->wert[0] = toSplit->wert[1]; toSplit->wert[1] = 0;
        return;
    }else if(beforeNode == NULL && (checkPointer(toSplit) == 0)){
        new1 = node4Init();
        new2 = node4Init();
        new1->ptr[0] = toSplit->ptr[0];
        new1->ptr[1] = toSplit->ptr[1];
        toSplit->ptr[0] = new1;
        new1->wert[0] = toSplit->wert[0]; toSplit->wert[0] = toSplit->wert[1]; toSplit->wert[1] = 0;
        new2->ptr[0] = toSplit->ptr[2];
        new2->ptr[1] = toSplit->ptr[3];
        toSplit->ptr[1] = new2;
        toSplit->ptr[2] = NULL;
        toSplit->ptr[3] = NULL;
        new2->wert[0] = toSplit->wert[2]; toSplit->wert[2] = 0;
        return;
    }
    new1 = node4Init();
    helpus = elementEinfuegen(beforeNode, toSplit->wert[1]);
    toSplit->wert[1] = 0;
    switch (helpus) {
        case 1:
            beforeNode->ptr[3] = beforeNode->ptr[2];
            beforeNode->ptr[2] = beforeNode->ptr[1];
            beforeNode->ptr[1] = new1;
            new1->wert[0] = toSplit->wert[2];
            toSplit->wert[2] = 0;
            new1->ptr[0] = toSplit->ptr[2];
            new1->ptr[1] = toSplit->ptr[3];
            toSplit->ptr[2] = NULL;
            toSplit->ptr[3] = NULL;
            break;
        case 2:
            beforeNode->ptr[3] = beforeNode->ptr[2];
            beforeNode->ptr[2] = new1;
            new1->wert[0] = toSplit->wert[2];
            toSplit->wert[2] = 0;
            new1->ptr[0] = toSplit->ptr[2];
            new1->ptr[1] = toSplit->ptr[3];
            toSplit->ptr[2] = NULL;
            toSplit->ptr[3] = NULL;
            break;
        case 3:
            beforeNode->ptr[3] = new1;
            new1->wert[0] = toSplit->wert[2];
            toSplit->wert[2] = 0;
            new1->ptr[0] = toSplit->ptr[2];
            new1->ptr[1] = toSplit->ptr[3];
            toSplit->ptr[2] = NULL;
            toSplit->ptr[3] = NULL;
            break;
        default:
            break;
    }
}

/**
 * Die Funktion einfuegen implementiert die Einfüge-Operation eines Schlüssels in den Baum,
 * einschließlich des Splittens eines Knotens:
 * Die Funktion arbeitet rekursiv.
 * @param first
 * @param beforeNode
 * @param key
 */
void einfuegen(struct node4 *first, struct node4 * beforeNode, int key) {

    while (1) {
        if (nodeSize(first) == 3 && (beforeNode != first)) {
            splitNode(first, beforeNode); // Split, falls der Knoten voll ist
            if(beforeNode == NULL){
                einfuegen(first, beforeNode, key); // Rekursion für Wurzel-Split
            }
            else{
                first = beforeNode;
                einfuegen(first, beforeNode, key);
            }
            break;
        }
        if (checkPointer(first) == 1) { // Wenn Blattknoten erreicht
            if(elementEinfuegen(first, key) == 0){
                printf("Fehler in der elementEinfügen Funktion\n");
            }
            break;
        } else {
            beforeNode = first;
            first = first->ptr[checkWay(first, key)]; // Rekursion für den nächsten Knoten
            einfuegen(first, beforeNode, key);
            break;
        }
    }
}

/**
 * Läuft in Abhängigkeit von checkWay die Knoten ab und printet, wenn Element gefunden wurde.
 * Wenn node = NULL wurde das Element auf dem Pfad nicht gefunden.
 * Die Funktion arbeitet rekursiv.
 * @param node
 * @param toSearch
 */
int elementSuchen(struct node4 *node, int toSearch, int *wayOfLife, int p, int vergleiche){
    int i;
    for(i = 0; i < nodeSize(node); i++){
        vergleiche += 1;
        if(toSearch == node->wert[i]){
            printf("Das Element '%d' wurde gefunden!\n", toSearch);
            printf("Es waren '%d' Vergleiche notwendig!\n\n", vergleiche);
            wayOfLife[p] = -1;
            return 1;
        }
        if(toSearch < node->wert[i]){
            break;
        }
    }
    wayOfLife[p] = checkWay(node, toSearch);
    p += 1;
    node = node->ptr[checkWay(node, toSearch)];
    if(node == NULL){
        printf("Das Element '%d' konnte nicht gefunden werden!\n\n",  toSearch);
        printf("Es waren '%d' Vergleiche notwendig!\n\n", vergleiche);
        wayOfLife[p + 1] = -1;
        return 0;
    }
    return elementSuchen(node, toSearch, wayOfLife, p, vergleiche);
}
/**
 * Läuft jeden Knoten ab und zählt dabei die Knoten mit.
 * Die Funktion arbeitet rekursiv.
 * @param node
 * @param counter
 * @return
 */
int anzahlNodes(struct node4 *node, int counter){
    int i;
    struct node4 *beforeNode = node4Init();
    beforeNode = node;
    for(i = 0; i < 4; i++){
        if(beforeNode->ptr[i] != NULL){
            node = beforeNode->ptr[i];
            counter = anzahlNodes(node, counter + 1);
        }
    }
    return counter;
}

/**
 * hoeheBaum läuft den Pfad ganz links runter und zählt in der Variable hoehe die Höhe mit.
 * Die Funktion arbeitet rekursiv.
 * @param node
 * @param hoehe
 * @return hoehe := Die Höhe des Baumes (linker Pfad)
 */
int hoeheBaum2(struct node4 *node, int hoehe){
    if(node->ptr[0] != NULL) {
        hoehe = hoeheBaum2(node->ptr[0], hoehe + 1);
    }
    return hoehe;
}

/**
 * hoeheBaum2 läuft den Pfad ganz rechts runter und zählt in der Variable hoehe die Höhe mit.
 * Die Funktion arbeitet rekursiv.
 * @param node
 * @param hoehe
 * @return hoehe := Die Höhe des Baumes (rechter Pfad)
 */
int hoeheBaum3(struct node4 *node, int hoehe){
    int i;
    for(i = 0; i < 4; i++){
        if(node->ptr[i] == NULL && checkPointer(node) == 0){
            hoehe = hoeheBaum3(node->ptr[i - 1], hoehe + 1);
            break;
        }
    }
    return hoehe;
}

/**
 * Die Funktion gibt die Elemente des Baumes in der Inorder Reihenfolge aus.
 * Die Funktion arbeitet rekursiv.
 * @param node
 */
void traverse(struct node4 *node){
    int i;
    struct node4 *beforeNode;
    beforeNode = node;
    for(i = 0; i < 4; i++){
        if(beforeNode->ptr[i] != NULL){
            node = beforeNode->ptr[i];
            anzahlKnoten += 1; // Knoten zählen
            traverse(node); // Rekursion für den nächsten Knoten
            if(i != 3 && beforeNode->wert[i] != 0){
                anzahlElemente += 1;
                printf("%d\n",beforeNode->wert[i]); // Wert ausgeben
            }
        }
    }
    for(int p = 0; p < 3; p++){
        if(node->wert[p] != 0 && (beforeNode->ptr[0] == NULL)){    //1 oder vllt doch 0???
            anzahlElemente += 1;
            printf("%d\n", node->wert[p]);
        }
    }
}

void printMenue(){
    printf("Menue zur Baumverwaltung:\n");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    printf("1. Sortiertes Einfuegen eines ELements                         |   5. Hoehe des Baumes ausgeben\n");
    printf("2. Ausgeben des gesamten Baumes (Inorder)                      |   6. Element im Baum suchen + Pfad ausgeben\n");
    printf("3. Anzahl Knoten ausgeben                                      |   7. <Hello, World> printen :)\n");
    printf("4. %04d zufaellige Integer einfuegen                           |   8. Programm beenden\n", MAX);
    printf("-----------------------------------------------------------------------------------------------------------\n");
    printf("Bitte geben Sie die Ziffer der gewuenschten Funktion ein. Es werden nur Zahlen im ges. Input beachtet!\n");
}

int nurIntAusString(char const *eingabe1, char *nurInt){
    int i = 0; int p = 0, m = 0;
    while(eingabe1[i] != '\n'){
        if((eingabe1[i] >= 48 && eingabe1[i] <= 57) || (eingabe1[i] == '-' && p == 0)){
            if(eingabe1[i] == 48 && m == 0){

            }else{
                nurInt[p] = eingabe1[i];
                m += 1;
            }
            p += 1;
            if((eingabe1[i + 1] < 48 || eingabe1[i + 1] > 57) && eingabe1[i + 1] != '-'){
                nurInt[p + 1] = '\n';
                break;
            }
        }
        i += 1;
    }
    if((nurInt[0] == '-' && p <= 1) || p == 0){
        nurInt[0] = '\n';
        return -1;
    }
    nurInt[p + 1] = '\n';
    return 1;
}

int intOK(int input){
    if(input > INT_MAX || input < INT_MIN){
        return 0;
    }
    return 1;
}

void deleteArray(char *object){
    int i = 0;
    while(object[i] != '\n'){
        object[i] = '\0';
        i += 1;
    }
}

void startProgramm(){

    struct node4 *first = node4Init();

    char keyInput[MAXMENUE]; char keyInputFiltered[MAXMENUE];
    int integerFuerSwitchCase;
    int key, searchReturn = 0;
    int array[32];

    while(1){
        printMenue();
        fflush(stdin);
        fflush(stdout);
        char input[MAXMENUE]; char inputFiltered[MAXMENUE];
        char *ptr = &input[0]; char *ptr2 = &inputFiltered[0];
        do{fgets(input, MAXMENUE, stdin);}
        while(input[0] == '\n');
        if(nurIntAusString(ptr, ptr2) == -1){
            integerFuerSwitchCase = -1;
        }else{
            integerFuerSwitchCase = atoi(inputFiltered);
        }
        deleteArray(ptr);
        deleteArray(ptr2);

        int zahlenArray[MAX]; int i;
        switch(integerFuerSwitchCase){
            case 1:
                // Einfügen eines einzelnen Schlüssels
                printf("Bitte geben sie einen KEY ein.\n");
                fflush(stdout);
                fflush(stdin);
                ptr = &keyInput[0]; ptr2 = &keyInputFiltered[0];
                fgets(keyInput, MAXMENUE, stdin);
                if(nurIntAusString(ptr, ptr2) == 1) {    //Bei nur Buchstaben wird einfuegen nicht aufgerufen
                    key = atoi(keyInputFiltered);           //Falls Input nur nicht-Integer, Atoi gibt eine int 0
                    if (intOK(key)) {
                        einfuegen(first, NULL, key);
                        printf("Der Key %d wurde erfolgreich in den Baum eingefuegt!\n\n", key);
                    } else {
                        printf("Zahl ist aus dem Wertebereich. Bitte eine Zahl zwischen %d und %d angeben. Danke\n\n",
                               INT_MIN, INT_MAX);
                    }
                }
                deleteArray(ptr);
                deleteArray(ptr2);
                break;
            case 2:
                printf("Baum wird ausgegeben:\n");
                anzahlElemente = 0;
                traverse(first);
                printf("\n");
                printf("Insgesamt %d Elemente im Baum\n\n\n", anzahlElemente);
                break;
            case 3:// Anzahl der Knoten ausgeben
                printf("Anzahl Knoten: %d\n\n\n", anzahlNodes(first, 1));
                break;
            case 4:
                /** Array mit zu sortierenden Zahlen füllen **/
                srand(clock());
                for(i = 0; i < MAX; i++){
                    zahlenArray[i] = rand()+1;  //Der Code verkraftet keine NULLEN >:o
                }
                for(i = 0; i < MAX; i++){
                    einfuegen(first, NULL, zahlenArray[i]);
                }
                printf("Der Baum wurde mit %d Integer-Werten gefuellt.\n\n", MAX);
                break;
            case 5:
                printf("Hoehe des Baumes ist %d!\n\n\n", hoeheBaum2(first, 1));
                break;
            case 6:
                printf("Bitte geben sie einen Key ein.\n");
                fflush(stdout);
                fflush(stdin);
                ptr = &keyInput[0]; ptr2 = &keyInputFiltered[0];
                fgets(keyInput, MAXMENUE, stdin);
                if(nurIntAusString(ptr, ptr2) == 1) {    //Bei nur Buchstaben wird linsert nicht aufgerufen
                    key = atoi(keyInputFiltered);           //Falls Input nur nicht-Integer, Atoi gibt eine int 0
                    if (intOK(key)) {
                        searchReturn = elementSuchen(first, key, array, 0, 0);
                    } else {
                        printf("Zahl ist aus dem Wertebereich. Bitte eine Zahl zwischen %d und %d angeben. Danke\n\n",
                               INT_MIN, INT_MAX);
                    }
                }
                deleteArray(ptr);
                deleteArray(ptr2);
                if(searchReturn) {
                    for (i = 0; array[i] != -1; i++) {
                        printf("%d. Pfad: Pointer %d\n",i+1, array[i]+1);
                    }
                }
                break;
            case 7:
                printf("Hello, World!   ");
                printf("Hallo, Welt!    \n");
                printf(":)\n\n");
                break;
            case 8:
                printf("Programm wird beendet...");
                exit(0);
            default:
                break;
        }
    }
}

int main() {
    startProgramm();
    return 0;
}

