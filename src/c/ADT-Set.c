#include "common.h"

/* Mengubah karakter kapital menjadi huruf kecil*/
char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

/* Perbandingan string secara case-insensitive */
static int cistrcmp(const char *a, const char *b) {
    while (*a && *b) {
        char ca = toLowerChar((unsigned char)*a);
        char cb = toLowerChar((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++; b++;
    }
    return toLowerChar((unsigned char)*a) - toLowerChar((unsigned char)*b);
}

/* KONSTRUKTOR */
/* I.S Set belum terdefinisi */
/* F.S. Set terdefinisi dengan size 0 */
void createSet(Set *set) {
    set->size = 0;
}

/* PROSEDUR */
/* Menambah elemen ke dalam Set */
boolean addToSet(Set *set, const char *str) {
    if (set->size >= MAX_SET_SIZE) {
        return FALSE;  // Set sudah penuh
    }
    if (isInSet(set, str)) {
        return FALSE;  // Elemen sudah ada
    }

    // Simpan dalam bentuk lowercase
    int i = 0;
    while (str[i] && i < MAX_USERNAME_LENGTH - 1) {
        set->data[set->size][i] = toLowerChar((unsigned char)str[i]);
        i++;
    }
    set->data[set->size][i] = '\0';

    set->size++;
    return TRUE;
}

/* VALIDATOR */
/* Mengecek apakah elemen telah berada dalam set */
boolean isInSet(const Set *set, const char *str) {
    for (int i = 0; i < set->size; i++) {
        if (cistrcmp(set->data[i], str) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Mengecek apakah kombinasi semua karakter adalah huruf kapital atau huruf kecil */
boolean isAlphabetOnly(const char *str) {
    int i = 0;
    while (str[i] != '\0') {
        char c = str[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            return FALSE;
        }
        i++;
    }
    return TRUE;
}
