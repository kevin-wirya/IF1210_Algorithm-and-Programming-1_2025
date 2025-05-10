#include "common.h"


int load_file(const char *folder, char *nama_file, char *pilihan_file) {
    char path[1024];
    strcpy(path, folder);
    strcat(path, "/");
    strcat(path, nama_file);

    if (strcmp(pilihan_file, "user")){
        FILE *fuser = fopen(path, "r"); //ganti jadi fungsi/prosedur load user
        if (!fuser) {
            fprintf(stderr, "Gagal membuka file '%s'\n", path);
            return -1;
        }
        fclose(fuser);
    }
    else if (strcmp(pilihan_file, "obat")){
        FILE *fobat = fopen(path, "r"); //ganti jadi fungsi/prosedur load obat
        if (!fobat) {
            fprintf(stderr, "Gagal membuka file '%s'\n", path);
            return -1;
        }
        fclose(fobat);
    }
    else if (strcmp(pilihan_file, "penyakit")){
        FILE *fpenyakit = fopen(path, "r"); //ganti jadi fungsi/prosedur load penyakit
        if (!fpenyakit) {
            fprintf(stderr, "Gagal membuka file '%s'\n", path);
            return -1;
        }
        fclose(fpenyakit);
    }
    else if (strcmp(pilihan_file, "obat_penyakit")){
        FILE *fobat_penyakit = fopen(path, "r"); //ganti jadi fungsi/prosedur load obat_penyakit
        if (fobat_penyakit) {
            fprintf(stderr, "Gagal membuka file '%s'\n", path);
            return -1;
        }
        fclose(fobat_penyakit);
    }

    return 0;
}

int load_folder(char *folder) {
    // Pilih folder target untuk load lewat argumen, default "file"

    printf("Loading %s...\n", folder);

    char namafile[512];
    strcpy(namafile, "user.csv");
    if (load_file(folder, namafile, "user") < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    else     printf("Building hospital...\n");

    strcpy(namafile, "obat.csv");
    if (load_file(folder, namafile, "obat") < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    else     printf("Preparing medications...\n");
    
    strcpy(namafile, "penyakit.csv");
    if (load_file(folder, namafile, "penyakit") < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    else     printf("Saving lives...\n");

    strcpy(namafile, "obat_penyakit.csv");
    if (load_file(folder, namafile, "obat_penyakit") < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    else     printf("Finding sponsors...\n");

    return EXIT_SUCCESS;
}
