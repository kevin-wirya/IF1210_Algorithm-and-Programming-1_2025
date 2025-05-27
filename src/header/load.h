#ifndef LOAD_H
#define LOAD_H

/* Load File */
int loadFile(const char *folder, 
    char *nama_file, 
    char *pilihan_file, 
    Denah* denah_rumah_sakit,
    ListDin* users, 
    int *userCount, 
    int* capacity, 
    Set* usernameSet, 
    ListStatObat* obatList,
    ListStatPenyakit* penyakitList,
    ListStatObatPenyakit* obatPenyakitList); 


/* Load Folder */
int loadFolder(int argc, 
    char *argv[], 
    Denah *denah_rumah_sakit,
    ListDin *users,
    int* user_count, 
    int* capacity, 
    Set* usernameSet, 
    ListStatObat* obatList,
    ListStatPenyakit* penyakitList,
    ListStatObatPenyakit* obatPenyakitList);
#endif
