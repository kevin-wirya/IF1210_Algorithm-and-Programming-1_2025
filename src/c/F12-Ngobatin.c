#include "common.h"

void Ngobatin(Denah *peta, ListDin* users, ListStatObatPenyakit list_obat, ListStatPenyakit list_penyakit,ListStatObat namaobat, User** currentuser){
    if ((*currentuser) == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp((*currentuser)->role, "dokter") != 0 )
    {
        printf("Pengobatan hanya bisa dilakukan oleh dokter!\n");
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
    int idPenyakit;
    int idUsertemp = peta->dalam_ruangan[row-1][col-1].head->value; // ID ASLI
    int idUser; // INDEX PADA BUFFER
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
    if (peta->status_pasien[idUsertemp-1] != 1)
    {
        printf("Pasien belum di diagnosa, silahkan diagnosa pasien terlebih dahulu sebelum melakukan pengobatan\n");
        return;
    }

    if (idUsertemp > peta->maxIDpasien)
    {
        peta->maxIDpasien = idUser; // untuk membantu proses realokasi memori, agar tidak menghapus data pasien yang sudah ada
    }

    for (int i = 1; i <= list_penyakit.nEff; i++)
    {
        if (strcmp(list_penyakit.buffer[i].nama_penyakit, users->buffer[idUser].riwayat_penyakit ) == 0)
        {
            idPenyakit = i;
            break;
        }
    }

    for (int i = 0; i < list_obat.nEff; i++)
    {
        if (list_obat.buffer[i].penyakit_id == idPenyakit)
        {
            int idObat = list_obat.buffer[i].obat_id;
            Node *node = CreateNewNode(idObat);
            if (idUser >= peta->inv.actualCapacity)
            {
                expandInventory(&peta->inv,idUser);
            }
            InsertHead(peta->inv.arr[idUsertemp-1].head,node);
            printf("Memberikan obat %s\n",namaobat.buffer[idObat-1].nama_obat);
            printf("Urutan minum : %d\n", list_obat.buffer[i].urutan_minum);
            printf("Kepada %s\n", users->buffer[idUser].username);
        }
    }

    peta->status_pasien[idUsertemp-1] = 2; // status pasien menjadi sedang melalui pengobatan
    Node *temporary =peta->dalam_ruangan[row-1][col-1].head;
    peta->dalam_ruangan[row-1][col-1].head = peta->dalam_ruangan[row-1][col-1].head->next;
    free(temporary);
    // Pasien sudah diobati sehingga dikeluarkan dari queue dalam ruangan

    if (lengthQueue(&peta->antrian_ruangan[row-1][col-1])!= 0) // penambahan pasien dalam ruangan dari antrian luar
    {
        int val = peta->antrian_ruangan[row-1][col-1].head->value;
        peta->antrian_ruangan[row-1][col-1].head = peta->antrian_ruangan[row-1][col-1].head->next;
        enqueue(&peta->dalam_ruangan[row-1][col-1], val);
    }
    
}

