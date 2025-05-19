#ifndef LOAD_H
#define LOAD_H

/* Load File */
int loadFile(const char *folder, 
    char *nama_file, 
    char *pilihan_file, 
    ListDin* users, 
    int *userCount, 
    int* capacity, 
    Set* usernameSet, 
    ListStatObat* obatList,
    ListStatPenyakit* penyakitList); 


/* Load Folder */
int loadFolder(int argc, 
    char *argv[], 
    ListDin *users,
    int* user_count, 
    int* capacity, 
    Set* usernameSet, 
    ListStatObat* obatList,
    ListStatPenyakit* penyakitList);
#endif
