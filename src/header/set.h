#ifndef SET_H
#define SET_H

#include "common.h"

#define MAX_SET_SIZE 100  // Maksimal elemen dalam set
#define MAX_USERNAME_LENGTH 50  // Maksimal panjang username

typedef struct {
    char data[MAX_SET_SIZE][MAX_USERNAME_LENGTH]; // Array untuk menyimpan elemen
    int size;  // Jumlah elemen yang ada di Set
} Set;

/* KONSTRUKTOR */
/* I.S Set belum terdefinisi */
/* F.S. Set terdefinisi dengan size 0 */
void createSet(Set *set);

/* PROSEDUR */
/* Menambahkan elemen ke dalam set */
boolean addToSet(Set *set, const char *str);

/* VALIDATOR */
/* Mengecek apakah elemen telah berada dalam set */
boolean isInSet(const Set *set, const char *str);

/* Mengecek apakah kombinasi semua karakter adalah huruf kapital atau huruf kecil */
boolean isAlphabetOnly(const char *str);

#endif
