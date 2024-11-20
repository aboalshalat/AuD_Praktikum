#include<stdio.h>
#include<stdlib.h>

struct Element{
    int key;
    struct Element *next;
};

struct Element * lInit();
void lInsert (struct Element ** first, int key);
int isEmpty (struct Element * first);
void printList (struct Element * first);
void lClear(struct Element **first);

struct Element * lInit(){
    struct Element * e = calloc(1, sizeof(struct Element));
    if(!e)
    {
        printf("Error allocating memory for opt\n");
        exit(1);
    }
    e->key = 0;
    e->next = NULL;
    return e;
}
void lInsert (struct Element ** first, int key){
    struct Element * newElement = lInit();
    newElement->key = key;

    if (isEmpty(*first) || key <= (*first)->key) {
        newElement->next = *first;
        *first = newElement;
    } else {
        struct Element *current = *first;
        while (!isEmpty(current->next) && current->next->key < key) {
            current = current->next;
        }
        newElement->next = current->next;
        current->next = newElement;
    }
}

int lDelete (struct Element ** first, int key){
    struct Element * current = *first;
    struct Element * previous = NULL;
    while (!isEmpty(current) && key != current->key){
        if(current->key > key ) return -1;
        previous = current;
        current = current->next;
    }
    if (isEmpty(current)){
        return -1;
    }
    if (isEmpty(previous)){
        *first = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
    return 1;
}
int isEmpty (struct Element * first){
    if (first == NULL) {
        return 1;
    } else {
        return 0;
    }
}
void printList (struct Element * first){
    struct Element* current = first;
    if (current == NULL) {
        return;
    }
    while (!isEmpty(current))
    {
        printf("%d",current->key);
        current = current->next;
        if (!isEmpty(current)){
            printf(", ");
        }
    }
}
void lClear(struct Element **first) {
    struct Element *current = *first;
    while (current != NULL) {
        struct Element *temp = current;
        current = current->next;
        free(temp);
    }
    *first = NULL;
}
int main2(){
    struct Element *list = NULL;
    int key,input;
    int cancel = 0;
    do {
        puts("");
        puts("______________________________________________________________");
        puts("|                          Menü                              |");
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
                printf("Geben Sie den Key ein: ");
                scanf("%d", &key);
                lInsert(&list, key);
                break;
            case 2:
                printf("Geben Sie den Key des zu loeschenden Elements ein: ");
                scanf("%d", &key);
                if (lDelete(&list, key) == -1) {
                    printf("Element mit Key %d wurde nicht gefunden.\n", key);
                } else {
                    printf("Element mit Key %d wurde gelöscht.\n", key);
                }
                break;
            case 3:
                printf("Liste:\n");
                printList(list);
                break;
            case 4:
                lClear(&list); // Freigabe des Speichers der Liste
                cancel = 1;
                break;
        }
    } while(!cancel);
    return 0;
}
