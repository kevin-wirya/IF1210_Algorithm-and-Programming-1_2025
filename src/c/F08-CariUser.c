#include "common.h"

// Header cetak data user dan pasien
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

// Binary search berdasarkan ID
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

// Sort pengguna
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

// Cari user umum (semua role)
void cariUser(ListDin* users, User* currentUser) {
    if (!OnlyManager(currentUser)) return;

    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);

    if (pilihan == 1) {
        int id;
        printf("\n>>> Masukkan nomor ID user: ");
        scanf("%d", &id);
        int idx = binarySearchID(users->buffer, users->nEff, id);
        if (idx == -1) {
            printf("\nTidak ditemukan pengguna dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan pengguna dengan nomor ID %d...\n", id);
            printHeaderUser();
            printUser(users->buffer[idx]);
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
    }
}

// Cari dokter
void cariDokter(ListDin* users, User* currentUser) {
    if (!OnlyManager(currentUser)) return;

    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);

    if (pilihan == 1) {
        int id;
        printf("\n>>> Masukkan nomor ID dokter: ");
        scanf("%d", &id);
        int idx = binarySearchID(users->buffer, users->nEff, id);
        if (idx == -1 || strcmp(users->buffer[idx].role, "dokter") != 0) {
            printf("\nDokter dengan ID %d tidak ditemukan!\n", id);
        } else {
            printf("\nMenampilkan dokter dengan ID %d...\n", id);
            printf("ID | Nama     \n");
            printf("---------------\n");
            printf("%-2d | %-8s\n", users->buffer[idx].id, users->buffer[idx].username);
        }
    } else if (pilihan == 2) {
        char nama[50];
        printf("\n>>> Masukkan nama dokter: ");
        scanf(" %[^\n]s", nama);
        int id = findIdByName(users, nama);
        if (id == -1 || strcmp(users->buffer[id].role, "dokter") != 0) {
            printf("\nDokter bernama %s tidak ditemukan!\n", nama);
        } else {
            printf("\nMenampilkan dokter dengan nama %s...\n", nama);
            printf("ID | Nama     \n");
            printf("---------------\n");
            printf("%-2d | %-8s\n", users->buffer[id].id, users->buffer[id].username);
        }
    } else {
        printf("Pilihan tidak valid.\n");
    }
}

// Cari pasien
void cariPasien(ListDin* users, User* currentUser) {
    if (!OnlyManager(currentUser)) return;

    printf("Cari berdasarkan?\n1. ID\n2. Nama\n3. Penyakit\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);

    if (pilihan == 1) {
        int id;
        printf("\n>>> Masukkan nomor ID pasien: ");
        scanf("%d", &id);
        int idx = binarySearchID(users->buffer, users->nEff, id);
        if (idx == -1 || strcmp(users->buffer[idx].role, "pasien") != 0) {
            printf("Tidak ditemukan pasien dengan ID %d!\n", id);
        } else {
            printf("\nMenampilkan pasien dengan ID %d...\n", id);
            printHeaderPasien();
            printPasien(users->buffer[idx]);
        }
    } else if (pilihan == 2) {
        char nama[50];
        printf("\n>>> Masukkan nama pasien: ");
        scanf(" %[^\n]s", nama);
        int id = findIdByName(users, nama);
        if (id == -1 || strcmp(users->buffer[id].role, "pasien") != 0) {
            printf("Tidak ditemukan pasien dengan nama %s!\n", nama);
        } else {
            printf("\nMenampilkan pasien dengan nama %s...\n", nama);
            printHeaderPasien();
            printPasien(users->buffer[id]);
        }
    } else if (pilihan == 3) {
        char penyakit[50];
        printf("\n>>> Masukkan nama penyakit: ");
        scanf(" %[^\n]s", penyakit);

        // Alokasi dinamis jika data besar
        User* hasil = malloc(users->nEff * sizeof(User));
        int jumlah = 0;

        for (int i = 0; i < users->nEff; i++) {
            if (strcmp(users->buffer[i].role, "pasien") == 0 &&
                strcmp(users->buffer[i].riwayat_penyakit, penyakit) == 0) {
                hasil[jumlah++] = users->buffer[i];
            }
        }

        if (jumlah == 0) {
            printf("Tidak ditemukan pasien dengan penyakit %s!\n", penyakit);
            free(hasil);
            return;
        }

        int byID, asc;
        printf("\nUrutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
        scanf("%d", &byID);
        printf("\nUrutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
        scanf("%d", &asc);

        sortUsers(hasil, jumlah, (byID == 1), (asc == 1));

        printf("\nMenampilkan pasien dengan penyakit %s dengan %s terurut %s...\n",
               penyakit,
               (byID == 1 ? "ID" : "Nama"),
               (asc == 1 ? "ASC" : "DESC"));

        printHeaderPasien();
        for (int i = 0; i < jumlah; i++) {
            printPasien(hasil[i]);
        }

        free(hasil);
    } else {
        printf("Pilihan tidak valid.\n");
    }
}
