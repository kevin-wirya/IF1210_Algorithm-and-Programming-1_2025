#include "common.h"

#define MAX_ACTION_LENGTH 50
#define INITIAL_CAPACITY 10

int main() {
    User* currentUser = NULL;

    Denah denahRumahSakit;
    createDenah(&denahRumahSakit);

    int userCount = 0;
    int capacity = INITIAL_CAPACITY;

    ListDin users;
    createListDin(&users, INITIAL_CAPACITY); 

    Set usernameSet;
    createSet(&usernameSet);

    loadUsers("file/user.csv", &users, &userCount, &capacity, &usernameSet);

    char actions[MAX_ACTION_LENGTH];
    while (1) {
        printf(">>> ");
        scanf("%s", actions);
        if (strcmp(actions, "LOGIN") == 0){
            if(currentUser == NULL){
                login(&users, &currentUser);  // Oper pointer
            } else {
                printf("Anda sedang login saat ini %s. Logout terlebih dahulu!\n", currentUser->username);
            }
        } else if (strcmp(actions, "REGISTER") == 0) {
            registerPasien(&users, &userCount, &capacity, &usernameSet);  // Juga oper pointer
        } else if (strcmp(actions, "PRINT") == 0) {
            printUsers(&users, userCount);
        } else if (strcmp(actions, "LOGOUT") == 0){
            logout(&currentUser);
        }else if (strcmp(actions, "TAMBAH_DOKTER") == 0)
        {
            if (currentUser == NULL)
            {
                printf("Login terlebih dahulu\n");
            }else{
                tambahDokter(&users, &userCount, &capacity, &usernameSet,currentUser);
            }
        }else if (strcmp(actions, "LIHAT_DENAH") == 0)
        {
            lihatDenah(&denahRumahSakit);
        }else if (strcmp(actions, "LIHAT_RUANGAN") == 0)
        {
            printf("Masukkan Kode Ruangan yang ingin dilihat\n");
            scanf("%s", actions);
            lihatRuangan(&denahRumahSakit,actions,users);
        }else if (strcmp(actions, "HELP") == 0){
            help(&currentUser);
        } else if (strcmp(actions, "LUPA_PASSWORD") == 0){
            LupaPassword(users, userCount);
        } 
        else {
            printf("Command tidak tersedia. Coba lagi");
        }
    }

    free(users.buffer);

    return 0;
}
