<<<<<<< HEAD
#include "common.h"



void loadPenyakit(const char* path, ListStatPenyakit* penyakitList){
    FILE* fpenyakit = fopen(path, "r");
    if (fpenyakit == NULL) {
        printf("Gagal membuka file %s\n", path);
        return;
    }

    char line[256];
    penyakitList->nEff = 0;

    fgets(line, sizeof(line), fpenyakit);

    while (fgets(line, sizeof(line), fpenyakit) != NULL && penyakitList->nEff < MAX_OBAT_PENYAKIT) {
        line[strcspn(line, "\n")] = 0;

        char fields[22][MAX_FIELD_LENGTH];
        parseline(line, fields, 22);

        penyakitList->buffer[penyakitList->nEff].id = atoi(fields[0]);
        strcpy(penyakitList->buffer[penyakitList->nEff].nama_penyakit, (fields[1]));
        penyakitList->buffer[penyakitList->nEff].suhu_tubuh_min = atof(fields[2]);
        penyakitList->buffer[penyakitList->nEff].suhu_tubuh_max = atof(fields[3]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_sistolik_min = atoi(fields[4]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_sistolik_max = atoi(fields[5]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_diastolik_min = atoi(fields[6]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_diastolik_max = atoi(fields[7]);
        penyakitList->buffer[penyakitList->nEff].detak_jantung_min = atoi(fields[8]);
        penyakitList->buffer[penyakitList->nEff].detak_jantung_max = atoi(fields[9]);
        penyakitList->buffer[penyakitList->nEff].saturasi_oksigen_min = atof(fields[10]);
        penyakitList->buffer[penyakitList->nEff].saturasi_oksigen_max = atof(fields[11]);
        penyakitList->buffer[penyakitList->nEff].kadar_gula_darah_min = atoi(fields[12]);
        penyakitList->buffer[penyakitList->nEff].kadar_gula_darah_max = atoi(fields[13]);
        penyakitList->buffer[penyakitList->nEff].berat_badan_min = atof(fields[14]);
        penyakitList->buffer[penyakitList->nEff].berat_badan_max = atof(fields[15]);
        penyakitList->buffer[penyakitList->nEff].tinggi_badan_min = atoi(fields[16]);
        penyakitList->buffer[penyakitList->nEff].tinggi_badan_max = atoi(fields[17]);
        penyakitList->buffer[penyakitList->nEff].kadar_kolesterol_min = atoi(fields[18]);
        penyakitList->buffer[penyakitList->nEff].kadar_kolesterol_max = atoi(fields[19]);
        penyakitList->buffer[penyakitList->nEff].trombosit_min = atoi(fields[20]);
        penyakitList->buffer[penyakitList->nEff].trombosit_max = atoi(fields[21]);
        penyakitList->nEff++;
    }
    fclose(fpenyakit);

};

void printPenyakit(ListStatPenyakit* penyakitList){
    printf("Keterangan:\n");
    printf("\tID: id penyakit\n");
    printf("\tNAME: nama penyakit\n");
    printf("\tTEML: suhu tubuh min\n");
    printf("\tTEMH: suhu tubuh\n");
    printf("\tSISL: tekanan darah sistolik min\n");
    printf("\tSISH: tekanan darah sistolik max\n");
    printf("\tDIAL: tekanan darah diastolik min\n");
    printf("\tDIAH: tekanan darah diastolik max\n");
    printf("\tJTGL: detak jantung min\n");
    printf("\tJTGH: detak jantung max\n");
    printf("\tOKSL: saturasi oksigen min\n");
    printf("\tOKSH: saturasi oksigen max\n");
    printf("\tGULL: kadar gula darah min\n");
    printf("\tGULH: kadar gula darah max\n");
    printf("\tBBL : berat badan min\n");
    printf("\tBBH : berat badan max\n");
    printf("\tTBL : tinggi badan min\n");
    printf("\tTBH : tinggi badan max\n");
    printf("\tKOLL: kadar kolestrol min\n");      
    printf("\tKOLH: kadar kolestrol max\n");
    printf("\tTROL: trombosit min\n");
    printf("\tTROH: trombosit max\n");
    printf("\n");
    
    char FMT[150] = "%4s|%-45s|%5s|%5s|%4s|%4s|%4s|%4s|%4s|%4s|%5s|%6s|%4s|%4s|%5s|%6s|%3s|%3s|%4s|%4s|%6s|%6s\n";
    printf(FMT, "ID", "NAME", "TEML", "TEMH", "SISL", "SISH", "DIAL", "DIAH", "JTGL", "JTGH", "OKSL", "OKSH", "GULL", "GULH", "BBL", "BBH", "TBL", "TBH", "KOLL", "KOLH", "TROL", "TROH");

    Penyakit p;
    char DATA_FMT[150] = "%4d|%-45s|%4.2f|%4.2f|%4d|%4d|%4d|%4d|%4d|%4d|%5.2f|%6.2f|%4d|%4d|%5.2f|%6.2f|%3d|%3d|%4d|%4d|%6d|%6d\n";
    for (int i = 1; i<penyakitList->nEff; ++i){
        p = penyakitList->buffer[i];
        printf(DATA_FMT, p.id, p.nama_penyakit, p.suhu_tubuh_min, p.suhu_tubuh_max, p.tekanan_darah_sistolik_min, p.tekanan_darah_sistolik_max, p.tekanan_darah_diastolik_min, p.tekanan_darah_diastolik_max, p.detak_jantung_min, p.detak_jantung_max, p.saturasi_oksigen_min, p.saturasi_oksigen_max, p.kadar_gula_darah_min, p.kadar_gula_darah_max, p.berat_badan_min, p.berat_badan_max, p.tinggi_badan_min, p.tinggi_badan_max, p.kadar_kolesterol_min, p.kadar_kolesterol_max, p.trombosit_min, p.trombosit_max);
    }
=======
#include "common.h"



void loadPenyakit(const char* path, ListStatPenyakit* penyakitList){
    FILE* fpenyakit = fopen(path, "r");
    if (fpenyakit == NULL) {
        printf("Gagal membuka file %s\n", path);
        return;
    }

    char line[256];
    penyakitList->nEff = 0;

    fgets(line, sizeof(line), fpenyakit);

    while (fgets(line, sizeof(line), fpenyakit) != NULL && penyakitList->nEff < MAX_OBAT_PENYAKIT) {
        line[strcspn(line, "\n")] = 0;

        char fields[22][MAX_FIELD_LENGTH];
        parseline(line, fields, 22);

        penyakitList->buffer[penyakitList->nEff].id = atoi(fields[0]);
        strcpy(penyakitList->buffer[penyakitList->nEff].nama_penyakit, (fields[1]));
        penyakitList->buffer[penyakitList->nEff].suhu_tubuh_min = atof(fields[2]);
        penyakitList->buffer[penyakitList->nEff].suhu_tubuh_max = atof(fields[3]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_sistolik_min = atoi(fields[4]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_sistolik_max = atoi(fields[5]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_diastolik_min = atoi(fields[6]);
        penyakitList->buffer[penyakitList->nEff].tekanan_darah_diastolik_max = atoi(fields[7]);
        penyakitList->buffer[penyakitList->nEff].detak_jantung_min = atoi(fields[8]);
        penyakitList->buffer[penyakitList->nEff].detak_jantung_max = atoi(fields[9]);
        penyakitList->buffer[penyakitList->nEff].saturasi_oksigen_min = atof(fields[10]);
        penyakitList->buffer[penyakitList->nEff].saturasi_oksigen_max = atof(fields[11]);
        penyakitList->buffer[penyakitList->nEff].kadar_gula_darah_min = atoi(fields[12]);
        penyakitList->buffer[penyakitList->nEff].kadar_gula_darah_max = atoi(fields[13]);
        penyakitList->buffer[penyakitList->nEff].berat_badan_min = atof(fields[14]);
        penyakitList->buffer[penyakitList->nEff].berat_badan_max = atof(fields[15]);
        penyakitList->buffer[penyakitList->nEff].tinggi_badan_min = atoi(fields[16]);
        penyakitList->buffer[penyakitList->nEff].tinggi_badan_max = atoi(fields[17]);
        penyakitList->buffer[penyakitList->nEff].kadar_kolesterol_min = atoi(fields[18]);
        penyakitList->buffer[penyakitList->nEff].kadar_kolesterol_max = atoi(fields[19]);
        penyakitList->buffer[penyakitList->nEff].trombosit_min = atoi(fields[20]);
        penyakitList->buffer[penyakitList->nEff].trombosit_max = atoi(fields[21]);
        penyakitList->nEff++;
    }
    fclose(fpenyakit);

};

void printPenyakit(ListStatPenyakit* penyakitList){
    printf("Keterangan:\n");
    printf("\tID: id penyakit\n");
    printf("\tNAME: nama penyakit\n");
    printf("\tTEML: suhu tubuh min\n");
    printf("\tTEMH: suhu tubuh\n");
    printf("\tSISL: tekanan darah sistolik min\n");
    printf("\tSISH: tekanan darah sistolik max\n");
    printf("\tDIAL: tekanan darah diastolik min\n");
    printf("\tDIAH: tekanan darah diastolik max\n");
    printf("\tJTGL: detak jantung min\n");
    printf("\tJTGH: detak jantung max\n");
    printf("\tOKSL: saturasi oksigen min\n");
    printf("\tOKSH: saturasi oksigen max\n");
    printf("\tGULL: kadar gula darah min\n");
    printf("\tGULH: kadar gula darah max\n");
    printf("\tBBL : berat badan min\n");
    printf("\tBBH : berat badan max\n");
    printf("\tTBL : tinggi badan min\n");
    printf("\tTBH : tinggi badan max\n");
    printf("\tKOLL: kadar kolestrol min\n");      
    printf("\tKOLH: kadar kolestrol max\n");
    printf("\tTROL: trombosit min\n");
    printf("\tTROH: trombosit max\n");
    printf("\n");
    
    char FMT[150] = "%4s|%-45s|%5s|%5s|%4s|%4s|%4s|%4s|%4s|%4s|%5s|%6s|%4s|%4s|%5s|%6s|%3s|%3s|%4s|%4s|%6s|%6s\n";
    printf(FMT, "ID", "NAME", "TEML", "TEMH", "SISL", "SISH", "DIAL", "DIAH", "JTGL", "JTGH", "OKSL", "OKSH", "GULL", "GULH", "BBL", "BBH", "TBL", "TBH", "KOLL", "KOLH", "TROL", "TROH");

    Penyakit p;
    char DATA_FMT[150] = "%4d|%-45s|%4.2f|%4.2f|%4d|%4d|%4d|%4d|%4d|%4d|%5.2f|%6.2f|%4d|%4d|%5.2f|%6.2f|%3d|%3d|%4d|%4d|%6d|%6d\n";
    for (int i = 1; i<penyakitList->nEff; ++i){
        p = penyakitList->buffer[i];
        printf(DATA_FMT, p.id, p.nama_penyakit, p.suhu_tubuh_min, p.suhu_tubuh_max, p.tekanan_darah_sistolik_min, p.tekanan_darah_sistolik_max, p.tekanan_darah_diastolik_min, p.tekanan_darah_diastolik_max, p.detak_jantung_min, p.detak_jantung_max, p.saturasi_oksigen_min, p.saturasi_oksigen_max, p.kadar_gula_darah_min, p.kadar_gula_darah_max, p.berat_badan_min, p.berat_badan_max, p.tinggi_badan_min, p.tinggi_badan_max, p.kadar_kolesterol_min, p.kadar_kolesterol_max, p.trombosit_min, p.trombosit_max);
    }
>>>>>>> main
};