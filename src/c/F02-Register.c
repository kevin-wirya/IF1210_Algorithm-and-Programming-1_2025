#include "common.h"


/* Max ID dari ListDin yang sudah ada sebelumnya */
static int maxid(ListDin *users){
    int lastmax = -1;
    for(int i = 0; i < users->nEff; i++){
        if(lastmax < users->buffer[i].id){
            lastmax = users->buffer[i].id;
        }
    }
    return lastmax;
}

/* Validasi bahwa username hanya huruf kapital dan hurufkecil */
#include "boolean.h" // jika kamu pakai tipe boolean dari ADT sendiri

/* Registrasi pasien */
void registerPasien(ListDin* users, int* userCount, int* capacity, Set* usernameSet, User** current_user) {
    if(*current_user != NULL){
        printf("Anda sedang login saat ini %s. Logout terlebih dahulu, donk!\n", (*current_user)->username);
        return;
    }

    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    printf("Username: ");
    scanf("%s", username);

    if (!isAlphabetOnly(username)) {
        printf("Registrasi gagal! Username hanya boleh terdiri dari huruf besar dan kecil.\n");
        return;
    }

    if (isInSet(usernameSet, username)) {
        printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username);
        return;
    }

    printf("Password: ");
    scanf("%s", password);

    // Cek dan expand kapasitas jika perlu
    if (*userCount >= *capacity) {
        expandListDin(users);
    }

    // Tambahkan username ke dalam Set
    addToSet(usernameSet, username);

    // Tambahkan informasi dari user baru ke buffer
    User newUser;
    newUser.id = maxid(users) + 1;
    strcpy(newUser.username, username);
    strcpy(newUser.password, password);
    strcpy(newUser.role, "pasien");

    // Data medis diinisialisasi menjadi 0
    strcpy(newUser.riwayat_penyakit, "");
    newUser.suhu_tubuh = 0.0;
    newUser.tekanan_darah_sistolik = 0;
    newUser.tekanan_darah_diastolik = 0;
    newUser.detak_jantung = 0;
    newUser.saturasi_oksigen = 0.0;
    newUser.kadar_gula_darah = 0;
    newUser.berat_badan = 0.0;
    newUser.tinggi_badan = 0;
    newUser.kadar_kolesterol = 0;
    newUser.trombosit = 0;

    // Inisialisasi inventory kosong
    createInventory(&newUser.inventory);

    // Inisialisasi stack perut kosong
    initStack(&newUser.perut);

    users->buffer[*userCount] = newUser;
    (*userCount)++;
    users->nEff = *userCount;

    printf("Pasien %s berhasil ditambahkan!\n", username);
}
