<<<<<<< HEAD
# include "common.h"

void clearScreen() {
    // ANSI escape code untuk clear layar dan pindah ke kiri atas
    printf("\x1b[2J\x1b[H");
}

void applyColor(const char *tag) {
    if (strcmp(tag, "<red>") == 0) printf("\x1b[31m");
    else if (strcmp(tag, "<yellow>") == 0) printf("\x1b[33m");
    else if (strcmp(tag, "<blue>") == 0) printf("\x1b[34m");
    else if (strcmp(tag, "<white>") == 0) printf("\x1b[97m");
    else if (strcmp(tag, "<reset>") == 0) printf("\x1b[0m");
}

void printASCIIArt(const char *filename) {
    // clearScreen();
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Cek apakah baris diawali tag warna
        if (line[0] == '<') {
            char tag[16];
            sscanf(line, "%15s", tag); // Ambil tag warna
            applyColor(tag);
            printf("%s", line + strlen(tag)); // Tampilkan sisanya
        } else {
            printf("%s", line);
        }
    }

    // Reset warna di akhir
    printf("\x1b[0m");
    fclose(file);
}
=======
# include "common.h"

void clearScreen() {
    // ANSI escape code untuk clear layar dan pindah ke kiri atas
    printf("\x1b[2J\x1b[H");
}

void applyColor(const char *tag) {
    if (strcmp(tag, "<red>") == 0) printf("\x1b[31m");
    else if (strcmp(tag, "<yellow>") == 0) printf("\x1b[33m");
    else if (strcmp(tag, "<blue>") == 0) printf("\x1b[34m");
    else if (strcmp(tag, "<white>") == 0) printf("\x1b[97m");
    else if (strcmp(tag, "<reset>") == 0) printf("\x1b[0m");
}

void printASCIIArt(const char *filename) {
    // clearScreen();
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Cek apakah baris diawali tag warna
        if (line[0] == '<') {
            char tag[16];
            sscanf(line, "%15s", tag); // Ambil tag warna
            applyColor(tag);
            printf("%s", line + strlen(tag)); // Tampilkan sisanya
        } else {
            printf("%s", line);
        }
    }

    // Reset warna di akhir
    printf("\x1b[0m");
    fclose(file);
}
>>>>>>> main
