// listdin.c
#include "common.h"
#include "listdin.h"

void createListDin(ListDin* l, int initialCapacity) {
    l->buffer = malloc(sizeof(User) * initialCapacity);
    l->nEff = 0;
    l->capacity = initialCapacity;
}

void expandListDin(ListDin* l) {
    l->capacity *= 2;
    l->buffer = realloc(l->buffer, sizeof(User) * l->capacity);
}

void deallocateListDin(ListDin* l) {
    free(l->buffer);
    l->nEff = 0;
    l->capacity = 0;
}
