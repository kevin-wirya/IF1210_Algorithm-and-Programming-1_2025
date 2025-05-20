#include "common.h"

#define MAX_ACTION_LENGTH 50
#define INITIAL_CAPACITY 10

int main(int argc, char *argv[]) {
    // Pembuatan list dinamik list_users
    ListDin list_users;
    User* current_user = NULL;
    int user_count = 0;
    int capacity = INITIAL_CAPACITY;
    createListDin(&list_users, INITIAL_CAPACITY); 

<<<<<<< HEAD
    // Pembuatan list statik list_obat, list_penyakit, dan list_obat_penyakit
    ListStatObat list_obat;
    ListStatPenyakit list_penyakit;
    ListStatObatPenyakit list_obat_penyakit;
=======
    // Pembuatan list statik obat dan penyakit
    ListStatObat list_obat;
    ListStatPenyakit list_penyakit;
>>>>>>> main

    // Pembuatan set username_set
    Set username_set;
    createSet(&username_set);

    // Pembuatan denah
    Denah denah_rumah_sakit;
    createDenah(&denah_rumah_sakit);

    // Pembuatan map alokasi dokter ke dalam ruangan berdasarkan namanya
    Map alokasi_dokter;
    alokasi_dokter.keytype = STRING;
    alokasi_dokter.valuetype = STRING;
    createMap(&alokasi_dokter,denah_rumah_sakit.curdynamicsize);
<<<<<<< HEAD

    // Load folder
    if (loadFolder(argc, argv, &list_users, &user_count, &capacity, &username_set, &list_obat, &list_penyakit, &list_obat_penyakit) == EXIT_FAILURE){
=======
    // // Load folder
    if (loadFolder(argc, argv, &users, &user_count, &capacity, &username_set, &list_obat, &list_penyakit) == EXIT_FAILURE){
>>>>>>> main
        return 0;
    }

    // Comman yang diberikan user
    char actions[MAX_ACTION_LENGTH];

<<<<<<< HEAD
    system("clear");
=======
>>>>>>> main
    printASCIIArt("file/rsnimon.txt");
    while (1) {
        printf(">>> ");
        scanf("%s", actions);
        if (strcmp(actions, "LOGIN") == 0){
            login(&list_users, &current_user); 
        } else if (strcmp(actions, "REGISTER") == 0) {
            if(current_user == NULL){
                registerPasien(&list_users, &user_count, &capacity, &username_set);
            } else {
                printf("Anda sedang login saat ini %s. Logout terlebih dahulu, donk!\n", current_user->username);
            }
        } else if (strcmp(actions, "LOGOUT") == 0){
            logout(&current_user);
        } else if (strcmp(actions, "LUPA_PASSWORD") == 0) {
            lupaPassword(list_users, user_count);
        } else if (strcmp(actions, "HELP") == 0) {
            help(&current_user);
        } else if (strcmp(actions, "LIHAT_DENAH") == 0) {
            lihatDenah(&denah_rumah_sakit);
        } else if (strcmp(actions, "LIHAT_RUANGAN") == 0) {
            printf("Masukkan Kode Ruangan yang ingin dilihat\n");
            scanf("%s", actions);
            lihatRuangan(&denah_rumah_sakit,actions,list_users);
        } else if (strcmp(actions, "UBAH_DENAH") == 0) {
            printf("Masukkan ukuran baru\n");
            int row,col;
            scanf("%d %d",&row,&col);
            denah_rumah_sakit.status_ruangan[3][3][0] = 1;
            ubahDenah(row,col, &denah_rumah_sakit);
        } else if (strcmp(actions, "PINDAH_DOKTER") == 0) {
            if (current_user == NULL) {
                printf("Login terlebih dahulu\n");
            } else {
                if (strcmp(current_user->role, "manager") != 0 || strcmp(current_user->role, "dokter") != 0){
                    printf("Perintah ini hanya untuk Manager, Bos! \n");
                } else {
                    printf("Masukkan Kode Ruangan Dari dokter yang ingin dipindahkan");
                    scanf("%s", actions);
                    pindahDokter(&denah_rumah_sakit, actions);
                }
            }
        } else if (strcmp(actions, "ASSIGN_DOKTER") == 0) {
            if (current_user == NULL) {
                printf("Login dulu, Boskuh!\n");
            } else {
                if (strcmp(current_user->role, "manager") != 0){
                    printf("Perintah ini hanya untuk Manger, Bos! \n");
                } else {
                    assignDokter(&denah_rumah_sakit, &list_users, &alokasi_dokter);
                }
            }
        } else if (strcmp(actions, "LIHAT_SEMUA_ANTRIAN") == 0) {
            if (current_user == NULL) {
                printf("Login dulu, Boskuh!\n");
            } else {
                if (strcmp(current_user->role, "manager") != 0)
                {
                    printf("Perintah ini hanya untuk Manger, Bos! \n");
                }else
                {
                    lihatSemuaAntrian(&denah_rumah_sakit,list_users);
                }
            }
        } else if (strcmp(actions, "TAMBAH_DOKTER") == 0){
            if (current_user == NULL) {
                printf("Login terlebih dahulu, Bos!\n");
            } else {
                tambahDokter(&list_users, &user_count, &capacity, &username_set,current_user);
            }
        } else if (strcmp(actions, "SAVE") == 0){
            saveDataToCSV(&list_users, &list_obat, &list_penyakit, &list_obat_penyakit);
        } else if (strcmp(actions, "EXIT") == 0) {
<<<<<<< HEAD
            exitProgram(&list_users, &list_obat, &list_penyakit, &list_obat_penyakit);
        } else if (strcmp(actions, "SHOW_OBATPENYAKIT") == 0){
            printObatPenyakit(&list_obat_penyakit);
        } else if (strcmp(actions, "SHOW_PENYAKIT") == 0){ //MASIH GA KELOAD
            printPenyakit(&list_penyakit);
        } else if (strcmp(actions, "PRINT_USER") == 0){
            printUsers(&list_users, user_count);
        } else if (strcmp(actions, "PRINT_OBAT") == 0){
            printObat(&list_obat);
        } else if (strcmp(actions, "PRINT_PENYAKIT") == 0){
            printPenyakit(&list_penyakit);
        } else if (strcmp(actions, "PRINT_OBAT_PENYAKIT") == 0){
            printObatPenyakit(&list_obat_penyakit);
=======
            exitProgram(&users, &list_obat);
        }else if (strcmp(actions, "SHOW_PENYAKIT") == 0){
            printPenyakit(&list_penyakit);
>>>>>>> main
        } else {
            printf("Command tidak tersedia. Coba lagi\n");
        }
    }

    free(list_users.buffer);
    return 0;
}
