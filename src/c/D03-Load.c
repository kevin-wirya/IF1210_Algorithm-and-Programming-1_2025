<<<<<<< HEAD
#include "common.h"

/* Load File */
int loadFile(const char *folder, 
    char *nama_file, 
    char *pilihan_file, 
    ListDin* users, 
    int *userCount, 
    int* capacity, 
    Set* usernameSet, 
    ListStatObat* obatList,
    ListStatPenyakit *penyakitList,
    ListStatObatPenyakit* obatPenyakitList)  //Butuh tambahan untuk konfig
    {

    char path[1024];
    strcpy(path, "file/");
    strcat(path, folder);
    strcat(path, "/");
    strcat(path, nama_file); //Buat path sesuai folder


    if (strcmp(pilihan_file, "user") == 0){
        loadUsers(path, users, userCount, capacity, usernameSet);
    }
    else if (strcmp(pilihan_file, "obat") == 0){
        loadObat(path, obatList);
    }
    else if (strcmp(pilihan_file, "penyakit") == 0){
        loadPenyakit(path, penyakitList);
    }
    else if (strcmp(pilihan_file, "obat_penyakit") == 0){
        loadObatPenyakit(path, obatPenyakitList);
    }

    return 0;
}

/* Load Folder */
int loadFolder(int argc, 
    char *argv[],
    ListDin *users,
    int* user_count, 
    int* capacity, 
    Set* usernameSet,
    ListStatObat* obatList,
    ListStatPenyakit* penyakitList,
    ListStatObatPenyakit* obatPenyakitList) {

    char folder[200];
    char folder_path[200];

    if (argc > 1){
        strcpy(folder, argv[1]);
    } else {
        printf("Tidak ada nama folder yang diberikan!\n");
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }

    strcpy(folder, argv[1]);
    strcpy(folder_path, "file/");
    strcat(folder_path, folder);

    struct stat st;
    if (stat(folder_path, &st) != 0 || !S_ISDIR(st.st_mode)) {
        fprintf(stderr, "Folder \"%s\" tidak ditemukan.\n", folder);
        return EXIT_FAILURE;
    }

    printf("Loading...\n");
    char namafile[512];
    printf("Cleaning ER...\n");
    strcpy(namafile, "user.csv");
    if (loadFile(folder, namafile, "user", users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }

    printf("Finding medications...\n");
    strcpy(namafile, "obat.csv");
    if (loadFile(folder, namafile, "obat", users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }    

    printf("Studying new diseases...\n");
    strcpy(namafile, "penyakit.csv");
    if (loadFile(folder, namafile, "penyakit", users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    
    printf("Saving lives...\n");
    strcpy(namafile, "obat_penyakit.csv");
    if (loadFile(folder, namafile, "obat_penyakit", users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    printf("Finding sponsors...\n");

    printf("Selamat datang kembali di rumah sakit Nimons !\n");
    return EXIT_SUCCESS;
}
=======
#include "common.h"

/* Load File */
int loadFile(const char *folder, 
    char *nama_file, 
    char *pilihan_file, 
    ListDin* users, 
    int *userCount, 
    int* capacity, 
    Set* usernameSet, 
    ListStatObat* obatList,
    ListStatPenyakit *penyakitList) 
    /*Perlu tambahkan parameter untuk load penyakit, obat_penyakit, dan kontigu*/
    {

    char path[1024];
    strcpy(path, "file/");
    strcat(path, folder);
    strcat(path, "/");
    strcat(path, nama_file);


    if (strcmp(pilihan_file, "user") == 0){
        loadUsers(path, users, userCount, capacity, usernameSet);
    }
    else if (strcmp(pilihan_file, "obat") == 0){
        loadObat(path, obatList);
    }
    else if (strcmp(pilihan_file, "penyakit") == 0){
        loadPenyakit(path, penyakitList);
    }
    // else if (strcmp(pilihan_file, "obat_penyakit") == 0){
    //     FILE *fobat_penyakit = fopen(path, "r"); //ganti jadi fungsi/prosedur load obat_penyakit
    //     if (!fobat_penyakit) {
    //         fprintf(stderr, "Gagal membuka file '%s'\n", path);
    //         return -1;
    //     }
    //     fclose(fobat_penyakit);
    // }

    return 0;
}

/* Load Folder */
int loadFolder(int argc, 
    char *argv[],
    ListDin *users,
    int* user_count, 
    int* capacity, 
    Set* usernameSet,
    ListStatObat* obatList,
    ListStatPenyakit* penyakitList) {

    char folder[200];
    char folder_path[200];

    if (argc > 1){
        strcpy(folder, argv[1]);
    } else {
        printf("Tidak ada nama folder yang diberikan!\n");
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }

    strcpy(folder, argv[1]);
    strcpy(folder_path, "file/");
    strcat(folder_path, folder);

    struct stat st;
    if (stat(folder_path, &st) != 0 || !S_ISDIR(st.st_mode)) {
        fprintf(stderr, "Folder \"%s\" tidak ditemukan.\n", folder);
        return EXIT_FAILURE;
    }

    printf("Loading...\n");
    char namafile[512];
    strcpy(namafile, "user.csv");
    if (loadFile(folder, namafile, "user", users, user_count, capacity, usernameSet, obatList, penyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }

    printf("Finding medications...\n");
    strcpy(namafile, "obat.csv");
    if (loadFile(folder, namafile, "obat", users, user_count, capacity, usernameSet, obatList, penyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }    

    printf("Studying new diseases...\n");
    strcpy(namafile, "penyakit.csv");
    if (loadFile(folder, namafile, "penyakit", users, user_count, capacity, usernameSet, obatList, penyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    
    printf("Saving lives...\n");

    // strcpy(namafile, "obat_penyakit.csv");
    // if (loadFile(folder, namafile, "obat_penyakit", users, user_count, capacity, usernameSet, obatList) < 0) {
    //     fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
    //     printf("Usage: ./main <<nama folder>>\n");
    //     return EXIT_FAILURE;
    // }
    // else     printf("Finding sponsors...\n");

    printf("Selamat datang kembali di rumah sakit Nimons !\n");
    return EXIT_SUCCESS;
}
>>>>>>> main
