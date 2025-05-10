#ifndef LOAD_H
#define LOAD_H

int loadFile(const char *folder, 
    char *nama_file, 
    char *pilihan_file, /*Parameter folder secara umum*/
    ListDin* users, 
    int *userCount, 
    int* capacity, 
    Set* usernameSet, /*Parameter untuk load user*/
    ListStatObat* obatList); /*Parameter untuk load obat*/


int loadFolder(int argc, 
    char *argv[], /*Parameter umum*/
    ListDin *users,
    int* user_count, 
    int* capacity, 
    Set* usernameSet, /*Parameter untuk load user*/
    ListStatObat* obatList );
#endif
