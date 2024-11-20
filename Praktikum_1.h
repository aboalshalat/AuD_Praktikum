#include <stdio.h>
#include <stdlib.h>

struct Element * linit();
void linsert(struct Element ** first, int key);
int isEmpty(struct Element * first);
void ldelete(struct Element ** first, int key);
void printList(struct Element * first);