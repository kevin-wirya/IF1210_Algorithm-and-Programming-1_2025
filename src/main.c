#include "common.h"

#define MAX_ACTION_LENGTH 50
#define INITIAL_CAPACITY 50

int main(int argc, char *argv[]){
    // Pembuatan list dinamik list_users; list statik list_users, list_obat, list_penyakit, list_obat_penyakit
    ListDin list_users;
    ListStatObat list_obat;
    ListStatPenyakit list_penyakit;
    ListStatObatPenyakit list_obat_penyakit;

    // Inisialisasi current_user menjadi 0
    User* current_user = NULL;
    int user_count = 0;
    int capacity = INITIAL_CAPACITY;
    createListDin(&list_users, INITIAL_CAPACITY); 

    // Pembuatan set username_set
    Set username_set;
    createSet(&username_set);

    // Pembuatan denah
    Denah denah_rumah_sakit;
    createDenah(&denah_rumah_sakit);

    system("clear"); // Clear terminal
    printASCIIArt("file/rsnimon.txt");
    // D03 - Load
    if (loadFolder(argc, argv, &denah_rumah_sakit, &list_users, &user_count, &capacity, &username_set, &list_obat, &list_penyakit, &list_obat_penyakit) == EXIT_FAILURE){
        return 0;
    }
    char actions[MAX_ACTION_LENGTH];
    // Input command yang diberikan pengguna program
    while (1) {
        printf(">>> ");
        scanf("%s", actions);
        if (strcmp(actions, "LOGIN") == 0){
            // F01 - Login [All]
            login(&list_users, &current_user); 
        } else if (strcmp(actions, "REGISTER") == 0) {
             // F02 - Register Pasien [All]
            registerPasien(&list_users, &user_count, &capacity, &username_set, &current_user); 
        } else if (strcmp(actions, "LOGOUT") == 0){
            // F03 - Logout [All]
            logout(&current_user); 
        } else if (strcmp(actions, "LUPA_PASSWORD") == 0) {
            // F04 - Lupa Password [All]
            lupaPassword(list_users, user_count, &current_user); 
        } else if (strcmp(actions, "HELP") == 0) {
            // F05 - Help [All]
            help(&current_user); 
        } else if (strcmp(actions, "LIHAT_DENAH") == 0) {
            // F06/D01 - Denah Rumah Sakit, Lihat Denah [All]
            lihatDenah(&denah_rumah_sakit); 
        } else if (strcmp(actions, "LIHAT_RUANGAN") == 0) {
            // F06/D01 - Denah Rumah Sakit, Lihat Ruangan [All]
            printf("Masukkan Kode Ruangan yang ingin dilihat\n");
            scanf("%s", actions);
            lihatRuangan(&denah_rumah_sakit, actions, list_users);
        } else if (strcmp(actions, "LIHAT_USER") == 0) {
            // F07 - Lihat User, Lihat User (ID, Nama, Role, dan Penyakit) [Manajer]
            lihatUser(&list_users, current_user);
        } else if (strcmp(actions, "LIHAT_PASIEN") == 0) {
            // F07 - Lihat User, Lihat Pasien (ID, Nama, dan Penyakit) [Manajer]
            lihatPasien(&list_users, current_user);
        } else if (strcmp(actions, "LIHAT_DOKTER") == 0) {
            // F07 - Lihat User, Lihat Dokter (ID, Nama) [Manajer]
            lihatDokter(&list_users, current_user);
        }else if (strcmp(actions, "CARI_USER") == 0) {
            // F08 - Cari User, Cari User (ID, Nama, Role, Penyakit) [Manajer]
            cariUser(&list_users, current_user);
        }else if (strcmp(actions, "CARI_PASIEN") == 0) {
            // F08 - Cari User, Cari Pasien (ID, Nama, Penyakit) [Manajer]
            cariPasien(&list_users, current_user);
        }else if (strcmp(actions, "CARI_DOKTER") == 0) {
            // F08 - Cari User, Cari Dokter (ID, Nama) [Manajer]
            cariDokter(&list_users, current_user);
        } else if (strcmp(actions, "LIHAT_SEMUA_ANTRIAN") == 0) {
            // F09/D02 - Lihat Antrian [Manajer]
            lihatSemuaAntrian(&denah_rumah_sakit,&list_users, current_user);
        } else if (strcmp(actions, "TAMBAH_DOKTER") == 0){
            // F10 - Tambah Dokter, Assign Dokter [Manajer]
            tambahDokter(&list_users, &user_count, &capacity, &username_set, current_user);
        } else if (strcmp(actions, "ASSIGN_DOKTER") == 0) {
            // F10 - Tambah Dokter, Assign Dokter [Manajer]
            assignDokter(&denah_rumah_sakit, &list_users, current_user);
        }else if (strcmp(actions, "DIAGNOSIS") == 0) {
            // F11 - Diagnosis [Dokter]
            diagnosis(&denah_rumah_sakit,&list_users,&list_penyakit,&current_user);
        }else if (strcmp(actions, "NGOBATIN") == 0) {
            // F12 - Ngobatin [Dokter]
            ngobatin(&denah_rumah_sakit,&list_users,list_obat_penyakit,list_penyakit,list_obat,&current_user);
        } else if (strcmp(actions, "PULANG") == 0){
            // F13 - Pulang [Pasien]
            pulangDok(&denah_rumah_sakit, &list_users, list_obat_penyakit, list_penyakit, list_obat, &current_user);
        } else if (strcmp(actions, "DAFTAR_CHECKUP") == 0){
            // F14 - Daftar Checkup [Pasien]
            checkup(&denah_rumah_sakit, &list_users, current_user);
        } else if (strcmp(actions, "ANTRIAN") == 0){
            // F15 - Antrian Saya! [Pasien]
            antrianPasien(denah_rumah_sakit, list_users, &current_user);
        } else if (strcmp(actions, "MINUM_OBAT") == 0){
            // F16 - Minum Obat [Pasien]
            minumObat(current_user, list_obat);
        } else if (strcmp(actions, "PENAWAR") == 0){
            // F17 - Minum Penawar [Pasien]
            minumPenawar(current_user, list_obat);
        } else if (strcmp(actions, "EXIT") == 0) {
            // F16 - Exit [All]
            exitProgram(&list_users, &list_obat, &list_penyakit, &list_obat_penyakit, &denah_rumah_sakit);
        } 
        

        
        // Spesifikasi Tambahan
        // D01, D02, D03 sudah diimplementasikan di atas
        else if (strcmp(actions, "SAVE") == 0){
            // D04 - Save [All]
            saveData(&list_users, &list_obat, &list_penyakit, &list_obat_penyakit, &denah_rumah_sakit);
        
        

        // Fitur Bonus
        } else if (strcmp(actions, "UBAH_DENAH") == 0) {
            // B02 - Denah Dinamis, Ubah Denah [Manajer]
            ubahDenah(&denah_rumah_sakit, current_user);
        } else if (strcmp(actions, "UBAH_KAPASITAS_DENAH") == 0) {
            // B02 - Denah Dinamis, Ubah Kapasitas Denah [Manajer]
            ubahKapasitas(&denah_rumah_sakit, current_user);
        } else if (strcmp(actions, "PINDAH_DOKTER") == 0) {
            // B02 - Denah Dinamis, Pindahkan Dokter [Manajer]
            pindahDokter(&denah_rumah_sakit, current_user);
        
        
        
        // Fitur Tambahan untuk Pengecekan
        // } else if (strcmp(actions, "PRINT_USER") == 0){
        //     printUsers(&list_users, user_count);
        // } else if (strcmp(actions, "PRINT_OBAT") == 0){
        //     printObat(&list_obat);
        // } else if (strcmp(actions, "PRINT_PENYAKIT") == 0){
        //     printPenyakit(&list_penyakit);
        // } else if (strcmp(actions, "PRINT_OBAT_PENYAKIT") == 0){
        //     printObatPenyakit(&list_obat_penyakit);
        } else if (strcmp(actions, "CEK_PERUT") == 0){
            printPerutPasien(*current_user, list_obat);
        } else if (strcmp(actions, "CEK_INVENTORY") == 0) {
            printInventory(current_user, list_obat);
        }
        

        // Input command dari pengguna program tidak tersedia
        else {
            printf("Command tidak tersedia. Coba lagi\n");
        }

        printf("===================================================================================================================\n");
    }
    // Bebaskan memori untuk ListDin list_users
    free(list_users.buffer);
    return 0;
}
