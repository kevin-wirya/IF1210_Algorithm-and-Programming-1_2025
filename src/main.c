#include "common.h"

#define MAX_ACTION_LENGTH 150
int main() {
    ListDin* users = malloc(sizeof(ListDin));  // Allocate memory for ListDin
    int userCount = 0;
    int capacity = 0;

    Set usernameSet;
    createSet(&usernameSet);

    loadUsers("file/user.csv", &users, &userCount, &capacity, &usernameSet);

    char actions[MAX_ACTION_LENGTH];
    
    while (1){
        printf(">>> ");
        scanf("%s", actions);
        if(strcmp(actions, "LOGIN") == 0){
            login(users);
        } else if (strcmp(actions, "REGISTER") == 0){
            registerPasien(&users, &userCount, &capacity, &usernameSet);
        } else if(strcmp(actions, "PRINT") == 0){
            printUsers(users, userCount);
        } else {
            break;
        }
    }
    // Freeing memory after use
    free(users->buffer);  // Free the buffer first
    free(users);  // Then free the ListDin pointer

    return 0;
}
