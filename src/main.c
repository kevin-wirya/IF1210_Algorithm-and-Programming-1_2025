#include "common.h"

#define MAX_ACTION_LENGTH 50

int main() {
    User users[MAX_USERS];
    int userCount;

    loadUsers("file/user.csv", users, &userCount);
    
    char action[MAX_ACTION_LENGTH];

    while(TRUE){
        printf(">>> ");
        scanf("%s", action);

        if(strcmp(action, "LOGIN") == 0){
            login(users, userCount);
        } else {
            break;
        }
    }

    return 0;
}
