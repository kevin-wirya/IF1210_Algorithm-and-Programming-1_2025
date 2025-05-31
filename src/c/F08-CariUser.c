#include "common.h"

void printHeaderUser() {
    printf("ID    | Nama                 | Role     | Penyakit\n");
    printf("-----------------------------------------------------------\n");
}

void printUser(User u) {
    printf("%-5d | %-20s | %-8s | %s\n", u.id, u.username, u.role, u.riwayat_penyakit);
}

void printHeaderPasien() {
    printf("ID    | Nama                 | Penyakit\n");
    printf("-----------------------------------------------------------\n");
}

void printPasien(User u) {
    printf("%-5d | %-20s | %s\n", u.id, u.username, u.riwayat_penyakit);
}

// Cek akses khusus Manager
int OnlyManager(User* current_user) {
    if (current_user == NULL || strcmp(current_user->role, "manager") != 0) {
        printf("Fitur ini hanya bisa diakses oleh Manager!\n");
        return 0;
    }
    return 1;
}

// Binary search berdasarkan ID (data diurutkan terlebih dahulu menurut ID)
int binarySearchID(User* arr, int n, int id) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m].id == id) return m;
        else if (arr[m].id < id) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

// Sequential search berdasarkan Nama (nama unik)
int sequentialSearchName(ListDin* users, const char* nama) {
    for (int i = 0; i < users->nEff; i++) {
        if (strcmp(users->buffer[i].username, nama) == 0) {
            return i;
        }
    }
    return -1;
}

// Urutkan pengguna menurut ID atau username serta desc atau ascs
void sortUsers(User* arr, int n, int byID, int asc) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int cmp = byID ? (arr[j].id - arr[j + 1].id) : strcmp(arr[j].username, arr[j + 1].username);
            if ((asc && cmp > 0) || (!asc && cmp < 0)) {
                User tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

// Mencari User (Pasien, Dokter, atau Manager)
void cariUser(ListDin* users, User* currentUser) {
    if (!OnlyManager(currentUser)) return;

    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    while (scanf("%d", &pilihan) != 1 || pilihan < 1 || pilihan > 2) {
        printf("Input tidak valid! Masukkan angka 1 atau 2!\n>>> Pilihan: ");
        while (getchar() != '\n');  // Bersihkan input buffer
    }

    if (pilihan == 1) {
        // Salin dan urutkan secara lokal berdasarkan ID
        int n = users->nEff;
        User temp[n];
        for (int i = 0; i < n; i++) {
            temp[i] = users->buffer[i];
        }
        sortUsers(temp, n, 1, 1); // sort by ID ascending

        int id;
        printf("\n>>> Masukkan nomor ID user: ");
        scanf("%d", &id);
        int idx = binarySearchID(temp, n, id);
        if (idx == -1) {
            printf("\nTidak ditemukan pengguna dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan pengguna dengan nomor ID %d...\n", id);
            printHeaderUser();
            printUser(temp[idx]);
        }
    } else if (pilihan == 2) {
        char nama[50];
        printf("\n>>> Masukkan nama user: ");
        scanf(" %[^\n]s", nama);
        int id = findIdByName(users, nama);
        if (id == -1) {
            printf("\nTidak ditemukan pengguna dengan nama %s!\n", nama);
        } else {
            printf("\nMenampilkan pengguna dengan nama %s...\n", nama);
            printHeaderUser();
            printUser(users->buffer[id]);
        }
    } else {
        printf("Pilihan tidak valid.\n");
        return;
    }
}

// Mencari Hanya Dokter
void cariDokter(ListDin* users, User* currentUser) {
    if (!OnlyManager(currentUser)) return;

    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    while (scanf("%d", &pilihan) != 1 || pilihan < 1 || pilihan > 2) {
        printf("Input tidak valid! Masukkan angka 1 atau 2!\n>>> Pilihan: ");
        while (getchar() != '\n');  // Bersihkan input buffer
    }

    if (pilihan == 1) {
        int n = users->nEff;
        User temp[n];
        for (int i = 0; i < n; i++) {
            temp[i] = users->buffer[i];
        }
        sortUsers(temp, n, 1, 1);

        int id;
        printf("\n>>> Masukkan nomor ID dokter: ");
        scanf("%d", &id);
        int idx = binarySearchID(temp, n, id);
        if (idx == -1 || strcmp(temp[idx].role, "dokter") != 0) {
            printf("\nTidak ditemukan dokter dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan dokter dengan nomor ID %d...\n", id);
            printHeaderUser();
            printUser(temp[idx]);
        }
    } else if (pilihan == 2) {
        char nama[50];
        printf("\n>>> Masukkan nama dokter: ");
        scanf(" %[^\n]s", nama);
        int id = findIdByName(users, nama);
        if (id == -1 || strcmp(users->buffer[id].role, "dokter") != 0) {
            printf("\nTidak ditemukan dokter dengan nama %s!\n", nama);
        } else {
            printf("\nMenampilkan dokter dengan nama %s...\n", nama);
            printHeaderUser();
            printUser(users->buffer[id]);
        }
    } else {
        printf("Pilihan tidak valid.\n");
        return;
    }
}

// Mencari Hanya Pasien
void cariPasien(ListDin* users, User* currentUser) {
    if (!OnlyManager(currentUser)) return;

    printf("Cari berdasarkan?\n1. ID\n2. Nama\n3. Penyakit\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    while (scanf("%d", &pilihan) != 1 || pilihan < 1 || pilihan > 3) {
        printf("Input tidak valid! Masukkan angka antara 1 s.d. 3!\n>>> Pilihan: ");
        while (getchar() != '\n');  // Bersihkan input buffer
    }

    if (pilihan == 1) {
        int n = users->nEff;
        User temp[n];
        for (int i = 0; i < n; i++) temp[i] = users->buffer[i];
        sortUsers(temp, n, 1, 1);

        int id;
        printf("\n>>> Masukkan nomor ID pasien: ");
        scanf("%d", &id);
        int idx = binarySearchID(temp, n, id);
        if (idx == -1 || strcmp(temp[idx].role, "pasien") != 0) {
            printf("\nTidak ditemukan pasien dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan pasien dengan nomor ID %d...\n", id);
            printHeaderUser();
            printUser(temp[idx]);
        }

    } else if (pilihan == 2) {
        char nama[50];
        printf("\n>>> Masukkan nama pasien: ");
        scanf(" %[^\n]s", nama);
        int id = findIdByName(users, nama);
        if (id == -1 || strcmp(users->buffer[id].role, "pasien") != 0) {
            printf("\nTidak ditemukan pasien dengan nama %s!\n", nama);
        } else {
            printf("\nMenampilkan pasien dengan nama %s...\n", nama);
            printHeaderUser();
            printUser(users->buffer[id]);
        }

    } else if (pilihan == 3) {
        char penyakit[100];
        printf("\n>>> Masukkan kata kunci penyakit: ");
        scanf(" %[^\n]s", penyakit);

        int found = 0;
        printf("\nMenampilkan pasien dengan penyakit '%s'...\n", penyakit);
        printHeaderPasien();
        for (int i = 0; i < users->nEff; i++) {
            if (strcmp(users->buffer[i].role, "pasien") == 0 &&
                strstr(users->buffer[i].riwayat_penyakit, penyakit) != NULL) {
                printPasien(users->buffer[i]);
                found = 1;
            }
        }
        if (!found) {
            printf("Tidak ditemukan pasien dengan penyakit '%s'\n", penyakit);
        }
    } else {
        printf("Pilihan tidak valid.\n");
        return;
    }
}

