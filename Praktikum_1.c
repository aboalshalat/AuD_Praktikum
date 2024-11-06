#include <stdio.h>
#include <stdlib.h>

struct Element {
    int value;
    struct Element *next;
};

struct Element* Iinit() {
    return NULL;
}

void Iinsert(struct Element ** fist, int key) {

}

void Idelete(struct Element ** first, int key) {

}

int isEmpty(struct Element *first) {
    if(first == NULL) {
        return 1;
    } else {
        return 0;
    }
}

void printList(struct Element * first) {
    struct Element *current = first;
    while(current != NULL) {
        printf("%d\n", current->value);
        current = current->next;
    }
}

void main() {


}