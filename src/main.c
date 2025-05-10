#include "common.h"

#define MAX_ACTION_LENGTH 50
#define INITIAL_CAPACITY 10

int main(int argc, char *argv[]) {
    //load folder sesuai di argumen ketika run file
    char path[512];
    char folder[512];
    strcpy(path, "file/");
    if (argc>1){
        strcpy(folder, argv[1]);
    }
    else{
        strcpy(folder, "default_files");
    }
    strcat(path, folder);

    printf("path: %s\n", path);


    if (load_folder(path) == EXIT_FAILURE){
        return 0;
    }

    User* current_user = NULL;
    int user_count = 0;
    int capacity = INITIAL_CAPACITY;

    // Pembuatan list dinamik users
    ListDin users;
    createListDin(&users, INITIAL_CAPACITY); 

    // Pembuatan list statik obat
    ListStatObat list_obat;
    loadObat("file/obat.csv", &list_obat);

    // Pembuatan set untuk username
    Set username_set;
    createSet(&username_set);
    loadUsers("file/user.csv", &users, &user_count, &capacity, &username_set);

    // Pembuatan denah
    Denah denah_rumah_sakit;
    createDenah(&denah_rumah_sakit);

    loadUsers("file/user.csv", &users, &user_count, &capacity, &username_set);

    char actions[MAX_ACTION_LENGTH];

    while (1) {
        printf(">>> ");
        scanf("%s", actions);
        if (strcmp(actions, "LOGIN") == 0){
            if(current_user == NULL){
                login(&users, &current_user); 
            } else {
                printf("Anda sedang login saat ini %s. Logout terlebih dahulu!\n", current_user->username);
            }
        } else if (strcmp(actions, "REGISTER") == 0) {
            registerPasien(&users, &user_count, &capacity, &username_set); 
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
        } else if (strcmp(actions, "TAMBAH_DOKTER") == 0){
            if (current_user == NULL)
            {
                printf("Login terlebih dahulu\n");
            }else{
                tambahDokter(&users, &user_count, &capacity, &username_set,current_user);
            }
        } else if (strcmp(actions, "PRINT_USER") == 0) {
            printUsers(&users, user_count);
        } else if (strcmp(actions, "PRINT_OBAT") == 0) {
            printObat(&list_obat);
        } else if (strcmp(actions, "SAVE") == 0){
            char folderName[100];
            printf("Masukkan nama folder: ");
            scanf("%s", folderName);
            saveDataToCSV(&users, &list_obat, folderName);
        } else {
            printf("Command tidak tersedia. Coba lagi\n");
        }
    }

    free(users.buffer);

    return 0;
}
