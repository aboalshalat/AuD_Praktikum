#include <stdio.h>
#include <stdlib.h>
#include "Praktikum_1.h"

struct Element {
    int key;
    struct Element *next;
};

struct Element *ende = { NULL };

struct Element* Iinit() {
    struct Element *newElement = calloc(1, sizeof(struct Element));
    if(!newElement){
        printf("Error allocating memory\n");
        exit(1);
    }
    newElement->next = NULL;
    newElement->key = 0;
    return newElement;
}

void Iinsert(struct Element ** first, int key) {
    struct Element *newElement = Iinit();
    newElement->key = key;
    if(isEmpty(*first) || key <= (*first)->key) {
        newElement->next = *first;
        *first = newElement;
    } else {
        struct Element *current = *first;
        while(!isEmpty(current->next) && current->next->key < key) {
            current = current->next;
        }
        newElement->next = current->next;
        current->next = newElement;
    }
}

int Idelete(struct Element ** first, int key) {
    struct Element *current = *first;
    struct Element *temp = NULL;

    while(!isEmpty(current) && key != current->key) {
        temp = current;
        current = current->next;
    }
    if(isEmpty(current)){
        return -1;
    }
    if(isEmpty(temp)){
        *first = current->next;
    }
    else {
        temp->next = current->next;
    }
    free(current);
    return 1;
}

int isEmpty(struct Element *first) {
    //empty mit end element vergleichen
    if(first->next == NULL) {
        return 1;
    } else {
        return 0;
    }
}

void printList(struct Element * first) {
    struct Element *current = first;
    if (current == NULL) {
        printf("List is empty\n");
    }
    while (!isEmpty(current)) {
        printf("%d", current->key);
        current = current->next;
        if (!isEmpty(current)) {
            printf(", ");
        }
    }
}

void Iclear(struct Element ** first) {
    struct Element *current = *first;
    while (current != NULL) {
        struct Element *temp = current;
        current = current->next;
        free(temp);
    }
    *first = NULL;
}
int main() {
    struct Element *list = NULL;
    int key,input;
    int cancel = 0;

    do {
        puts("");
        puts("______________________________________________________________");
        puts("|                         Menue                              |");
        puts("|  1. Sortiertes Einfuegen eines Elemente                    |");
        puts("|  2. Loeschen und Ausgeben des Elementes mit Schluessel key |");
        puts("|  3. Ausgeben der Liste                                     |");
        puts("|  4. Beenden des Programms                                  |");
        puts("|                                                            |");
        puts("|  Bitte geben Sie die Ziffer der gewuenschten Funktion ein: |");
        puts("|____________________________________________________________|");
        scanf("%d", &input);
        switch (input) {
            case 1:
                printf("Geben Sie bitte den Schluessel ein: ");
                scanf("%d", &key);
                Iinsert(&list, key);
                break;
            case 2:
                printf("Geben Sie bitte den key des zu loeschenden Elements ein: ");
                scanf("%d", &key);
                if(Idelete(&list, key) == -1) {
                    printf("Element mit key %d wurde nicht gefunden.\n", key);
                } else {
                    printf("Element mit key %d wurde geloescht.\n", key);
                }
                break;
            case 3:
                printf("list:");
                printList(list);
                break;
            case 4:
                Iclear(&list);
                cancel = 1;
                break;
        }
    } while(!cancel);
    return 0;
}