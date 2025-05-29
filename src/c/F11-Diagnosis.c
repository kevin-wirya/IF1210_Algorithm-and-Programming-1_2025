#include "common.h"

void Diagnosis(Denah *peta, ListDin* users, ListStatPenyakit *list_penyakit, User** currentuser){
    if ((*currentuser) == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp((*currentuser)->role, "dokter") != 0 )
    {
        printf("Diagnosis hanya bisa dilakukan oleh dokter!\n");
        return;
    }

    int row = -1,col = -1;
    for (int i = 0; i<peta->rows; ++i){ //Menunjukkan daftar dokter yang tersedia, termasuk yang dalam ruangannya udah penuh
        for (int j = 0; j<peta->cols; ++j){
            if (peta->status_ruangan[i][j] == (*currentuser)->id){
                row = i+1;
                col = j+1;
                break;
            }
        }
        if (row != -1)
        {
            break;
        }
    }
    if (banyakPasienDiRuangan(*peta,row-1,col-1) == 0)
    {
        printf("Ruangan kosong, Tidak ada pasien untuk di diagnosa\n");
        return;
    }
    
    int idUsertemp = peta->dalam_ruangan[row-1][col-1].head->value; // ID ASLI
    int idUser; // sebagai index pada buffer
    for (int i = 0; i < users->nEff; i++)
    {
        if (users->buffer[i].id == idUsertemp)
        {
            idUser = i;
        }
        
    }
    
    if (idUsertemp >= peta->capacitystatuspasien)
    {
        resizePeta(peta,peta->maxrow,peta->maxcol,peta->capacitystatuspasien*2);
    }
    if (peta->status_pasien[idUsertemp-1] == 1)
    {
        printf("Pasien sudah terdiagnosis, silahkan obati pasien terlebih dahulu sebelum melanjutkan ke pasien berikutnya\n");
        return;
    }
    if (peta->status_pasien[idUsertemp-1] == 2)
    {
        printf("Pasien sedang melakukan pengobatan, pasien harus sudah sembuh dari penyakit sebelumnya\n");
        Node *temporary =peta->dalam_ruangan[row-1][col-1].head;
        peta->dalam_ruangan[row-1][col-1].head = peta->dalam_ruangan[row-1][col-1].head->next; // pasien dikeluarkan dari antrian karena telah diobati
        free(temporary);
        return;
    }
    if (idUsertemp > peta->maxIDpasien)
    {
        peta->maxIDpasien = idUser; // untuk membantu proses realokasi memori, agar tidak menghapus data pasien yang sudah ada
    }
    
    for (int i = 1; i <= list_penyakit->nEff; i++)
    {
        if (checkAllDependencies(idUser, i, *list_penyakit, users) == 1)
        {
            printf("Pasien %s terdiagnosis dengan penyakit %s\n",users->buffer[idUser].username, list_penyakit->buffer[i].nama_penyakit);
            strcpy(users->buffer[idUser].riwayat_penyakit, list_penyakit->buffer[i].nama_penyakit);
            peta->status_pasien[idUsertemp-1] = 1; // ubah status pasien menjadi sudah di diagnosis
            return;
        }
    }
    printf("Pasien %s tidak terdiagnosis dengan penyakit apapun pada database\n",users->buffer[idUser].username);
    Node *temporary =peta->dalam_ruangan[row-1][col-1].head;
    peta->dalam_ruangan[row-1][col-1].head = peta->dalam_ruangan[row-1][col-1].head->next; // pasien dikeluarkan dari antrian karena telah diobati
    free(temporary);
    if (lengthQueue(&peta->antrian_ruangan[row-1][col-1]) != 0) // 
    {
        int val = peta->antrian_ruangan[row-1][col-1].head->value;
        peta->antrian_ruangan[row-1][col-1].head = peta->antrian_ruangan[row-1][col-1].head->next;
        enqueue(&peta->dalam_ruangan[row-1][col-1], val);
    }
    return;
}


boolean checkAllDependencies(int idU,int idPenyakit, ListStatPenyakit depends, ListDin *users){
    if (users->buffer[idU].detak_jantung < depends.buffer[idPenyakit].detak_jantung_min || users->buffer[idU].detak_jantung > depends.buffer[idPenyakit].detak_jantung_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].kadar_gula_darah < depends.buffer[idPenyakit].kadar_gula_darah_min || users->buffer[idU].detak_jantung > depends.buffer[idPenyakit].kadar_kolesterol_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].kadar_kolesterol < depends.buffer[idPenyakit].kadar_kolesterol_min || users->buffer[idU].kadar_kolesterol > depends.buffer[idPenyakit].kadar_kolesterol_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].saturasi_oksigen < depends.buffer[idPenyakit].saturasi_oksigen_min || users->buffer[idU].saturasi_oksigen > depends.buffer[idPenyakit].saturasi_oksigen_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].tekanan_darah_sistolik < depends.buffer[idPenyakit].tekanan_darah_sistolik_min || users->buffer[idU].tekanan_darah_sistolik > depends.buffer[idPenyakit].tekanan_darah_sistolik_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].suhu_tubuh < depends.buffer[idPenyakit].suhu_tubuh_min || users->buffer[idU].suhu_tubuh > depends.buffer[idPenyakit].suhu_tubuh_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].tekanan_darah_diastolik < depends.buffer[idPenyakit].tekanan_darah_diastolik_min || users->buffer[idU].tekanan_darah_diastolik > depends.buffer[idPenyakit].tekanan_darah_diastolik_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].tinggi_badan < depends.buffer[idPenyakit].tinggi_badan_min || users->buffer[idU].tinggi_badan > depends.buffer[idPenyakit].tinggi_badan_max)
    {
        return FALSE;
    }
    else if (users->buffer[idU].trombosit < depends.buffer[idPenyakit].trombosit_min || users->buffer[idU].trombosit > depends.buffer[idPenyakit].trombosit_max)
    {
        return FALSE;
    }
    return TRUE;
}