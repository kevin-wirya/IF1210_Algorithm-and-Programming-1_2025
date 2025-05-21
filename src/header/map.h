#ifndef MAP_H
#define MAP_H
#include "common.h"
typedef enum { INT, STRING, USER,QUEUE,STACK, QP,SP,UP } Type; // P = pointer
typedef struct {
    Type keytype;
    Type valuetype;
    union {                 //tipe datanya dinamis, untuk akses bisa melakukan [namavar].key[index].[tipe data yang di pakai(i/c/u/q/s)]
        int i;
        char* c;
        User u;
        // Queue q;
        Stack s;
        User *up;
        Queue *qp;
        Stack *sp;
    } *key,*value;
    int capacity;
    int neff;
} Map;

void createMap( Map *map, int initialcapacity);

void insertMap ( Map *map,const void* key, const void* value);

void resizeMap(Map *map);

void mapClear(Map *map);

int getMapIndex(Map *map,const void* key);

    // contoh implementasi
    // Map yep;
    // yep.keytype = STRING;
    // yep.valuetype = STRING;
    // createMap(&yep,10);
    // char* val ="Gacor Kang";
    // char* key = "angka1";
    // insertMap(&yep, &key, &val);
    // val = "betul kang";
    // key = "angka2";
    // insertMap(&yep, &key, &val);
    // printf("%s\n",yep.value[0].c);
    // val = "yap kang";
    // key = "angka3";
    // insertMap(&yep, &key, &val);
    // char* lookup = "angka3";
    // printf("%d\n", getMapIndex(&yep, &lookup));
    // output yang seharusnya keluar adalah "Gacor Kang"
    // sudah dites
#endif 