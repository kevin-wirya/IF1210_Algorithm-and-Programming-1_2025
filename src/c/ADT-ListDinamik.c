// listdin.c
#include "common.h"
#include "listdin.h"

/* I.S. l belum terdefinisi */
/* F.S. l terdefinisi dengan l.nEff = 0 dan l.capacity = 0*/
void createListDin(ListDin* l, int initialCapacity) {
    l->buffer = malloc(sizeof(User) * initialCapacity);
    l->nEff = 0;
    l->capacity = initialCapacity;
}

/* I.S. l terdefinisi*/
/* F.S. l.capacity diperbesar 2 kali lipat dan buffer diperbesar kembali*/
void expandListDin(ListDin* l) {
    l->capacity *= 2;
    l->buffer = realloc(l->buffer, sizeof(User) * l->capacity);
}

/* I.S> l terdefinisi */
/* F.S. Membebaskan memori l, l.nEff dan l.capacity menjadi 0*/
void deallocateListDin(ListDin* l) {
    free(l->buffer);
    l->nEff = 0;
    l->capacity = 0;
}
