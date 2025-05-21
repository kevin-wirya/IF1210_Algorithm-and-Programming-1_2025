#include "common.h"

#define MAX_ACTION_LENGTH 50
#define INITIAL_CAPACITY 10

int main(int argc, char *argv[]) {
    // Pembuatan list dinamik users
    ListDin users;
    User* current_user = NULL;
    int user_count = 0;
    int capacity = INITIAL_CAPACITY;
    createListDin(&users, INITIAL_CAPACITY); 

    // Pembuatan list statik obat dan penyakit
    ListStatObat list_obat;
    ListStatPenyakit list_penyakit;

    // Pembuatan set untuk username
    Set username_set;
    createSet(&username_set);

    // Pembuatan denah
    Denah denah_rumah_sakit;
    createDenah(&denah_rumah_sakit);

    // Pembuatan Map Alokasi Dokter ke ruangan  berdasarkan namanya
    Map alokasi_dokter;
    alokasi_dokter.keytype = STRING;
    alokasi_dokter.valuetype = STRING;
    createMap(&alokasi_dokter,denah_rumah_sakit.curdynamicsize);
    // Pembuatan Map Alokasi Pasien ke ruangan  berdasarkan namanya
    Map alokasi_pasien;
    alokasi_dokter.keytype = STRING;
    alokasi_dokter.valuetype = STRING;
    createMap(&alokasi_pasien,denah_rumah_sakit.curdynamicsize);
    // // Load folder
    if (loadFolder(argc, argv, &users, &user_count, &capacity, &username_set, &list_obat, &list_penyakit) == EXIT_FAILURE){
        return 0;
    }

    char actions[MAX_ACTION_LENGTH];

    printASCIIArt("file/rsnimon.txt");
    while (1) {
        printf(">>> ");
        scanf("%s", actions);
        if (strcmp(actions, "LOGIN") == 0){
            if(current_user == NULL){
                login(&users, &current_user); 
            } else {
                printf("Anda sedang login saat ini %s. Logout terlebih dahulu, donk!\n", current_user->username);
            }
        } else if (strcmp(actions, "REGISTER") == 0) {
            if(current_user == NULL){
                registerPasien(&users, &user_count, &capacity, &username_set);
            } else {
                printf("Anda sedang login saat ini %s. Logout terlebih dahulu, donk!\n", current_user->username);
            }
        } else if (strcmp(actions, "LOGOUT") == 0){
            logout(&current_user);
        } else if (strcmp(actions, "LUPA_PASSWORD") == 0) {
            lupaPassword(users, user_count);
        } else if (strcmp(actions, "HELP") == 0) {
            help(&current_user);
        } else if (strcmp(actions, "LIHAT_DENAH") == 0) {
            lihatDenah(&denah_rumah_sakit);
        } else if (strcmp(actions, "LIHAT_RUANGAN") == 0) {
            printf("Masukkan Kode Ruangan yang ingin dilihat\n");
            scanf("%s", actions);
            lihatRuangan(&denah_rumah_sakit,actions,users);
        }else if (strcmp(actions, "UBAH_DENAH") == 0) {
            ubahDenah(&denah_rumah_sakit, current_user);
        }else if (strcmp(actions, "PINDAH_DOKTER") == 0) {
            pindahDokter(&denah_rumah_sakit, current_user);
        }else if (strcmp(actions, "ASSIGN_DOKTER") == 0) {
            assignDokter(&denah_rumah_sakit, &users, &alokasi_dokter, current_user);
        }else if (strcmp(actions, "LIHAT_SEMUA_ANTRIAN") == 0) {
            lihatSemuaAntrian(&denah_rumah_sakit,users, current_user);
        }else if (strcmp(actions, "TAMBAH_DOKTER") == 0){
            tambahDokter(&users, &user_count, &capacity, &username_set, current_user);
        } else if (strcmp(actions, "SAVE") == 0){
            char folder_name[100];
            printf("Masukkan nama folder: ");
            scanf("%s", folder_name);
            saveDataToCSV(&users, &list_obat, folder_name);
        } else if (strcmp(actions, "EXIT") == 0) {
            exitProgram(&users, &list_obat);
        }else if (strcmp(actions, "SHOW_PENYAKIT") == 0){
            printPenyakit(&list_penyakit);
        } else {
            printf("Command tidak tersedia. Coba lagi\n");
        }
    }

    free(users.buffer);
    return 0;
}
