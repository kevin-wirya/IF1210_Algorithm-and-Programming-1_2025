#ifndef DIAGNOSIS_H
#define DIAGNOSIS_H
#include "common.h"

void Diagnosis(Denah *peta, ListDin* users, ListStatPenyakit *list_penyakit, User** currentuser);

boolean checkAllDependencies(int idU,int idPenyakit, ListStatPenyakit depends, ListDin *users);

#endif