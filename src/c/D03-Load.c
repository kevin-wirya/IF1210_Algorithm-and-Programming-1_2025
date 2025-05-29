#include "common.h"
#include "load-config.h"

/* Load File */
int loadFile(const char *folder, 
    char *nama_file, 
    char *pilihan_file, 
    Denah* denah_rumah_sakit,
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
    else if (strcmp(pilihan_file, "config") == 0){
        loadConfig(path, denah_rumah_sakit, users);
    }

    return 0;
}

/* Load Folder */
int loadFolder(int argc, 
    char *argv[],
    Denah *denah_rumah_sakit,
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
    if (loadFile(folder, namafile, "user", denah_rumah_sakit, users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }

    printf("Building rooms and walls...\n");
    strcpy(namafile, "config.txt");
    if (loadFile(folder, namafile, "config", denah_rumah_sakit, users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }

    printf("Finding medications...\n");
    strcpy(namafile, "obat.csv");
    if (loadFile(folder, namafile, "obat", denah_rumah_sakit, users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }    

    printf("Studying new diseases...\n");
    strcpy(namafile, "penyakit.csv");
    if (loadFile(folder, namafile, "penyakit", denah_rumah_sakit, users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    
    printf("Saving lives...\n");
    strcpy(namafile, "obat_penyakit.csv");
    if (loadFile(folder, namafile, "obat_penyakit", denah_rumah_sakit, users, user_count, capacity, usernameSet, obatList, penyakitList, obatPenyakitList) < 0) {
        fprintf(stderr, "Load gagal. Pastikan folder '%s' dan file '%s' ada.\n", folder, namafile);
        printf("Usage: ./main <<nama folder>>\n");
        return EXIT_FAILURE;
    }
    
    printf("Finding sponsors...\n");

    printf("Selamat datang kembali di rumah sakit Nimons!\n");
    printf("===================================================================================================================\n");
    return EXIT_SUCCESS;
}
