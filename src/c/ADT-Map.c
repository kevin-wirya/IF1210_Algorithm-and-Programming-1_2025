#include "common.h"

void createMap( Map *map, int initialcapacity){ // MAP.TYPE HARUS SELALU SUDAH DI INISIALISASI DENGAN SALAH SATU TIPE DATA YANG ADA 
    map->key = malloc(initialcapacity * sizeof(*map->key)); // SEPERTI "STRING","INT","USER","QUEUE" DLL
    map->value = malloc(initialcapacity * sizeof(*map->value));
    map->neff =0;
    map->capacity = initialcapacity;
}

void insertMap ( Map *map,const void* key, const void* value){
    if (map->neff >= map->capacity) {
        resizeMap(map);
    }

    switch (map->keytype) {
        case INT: map->key[map->neff].i = *(const int*)key; break;
        case STRING:
            map->key[map->neff].c = strdup(*(const char**)key);
            if (!map->key[map->neff].c) {
                fprintf(stderr, "Duplikasi string key gagal\n");
                exit(EXIT_FAILURE);
            }
            break;
        case USER: map->key[map->neff].u = *(const User*)key; break;
        // case QUEUE: map->key[map->neff].q = *(const Queue*)key; break;
        case STACK: map->key[map->neff].s = *(const Stack*)key; break;
        case UP: map->key[map->neff].up = (User*)key; break;
        case QP: map->key[map->neff].qp = (Queue*)key; break;
        case SP: map->key[map->neff].sp = (Stack*)key; break;
        default:
            fprintf(stderr, "Tipe Key tidak dikenal\n");
            exit(EXIT_FAILURE);
    }

    switch (map->valuetype) {
        case INT: map->value[map->neff].i = *(const int*)value; break;
        case STRING:
            map->value[map->neff].c = strdup(*(const char**)value);
            if (!map->value[map->neff].c) {
                if (map->keytype == STRING) free(map->key[map->neff].c);
                fprintf(stderr, "Duplikasi string value gagal\n");
                exit(EXIT_FAILURE);
            }
            break;
        case USER: map->value[map->neff].u = *(const User*)value; break;
        // case QUEUE: map->value[map->neff].q = *(const Queue*)value; break;
        case STACK: map->value[map->neff].s = *(const Stack*)value; break;
        case UP: map->value[map->neff].up = (User*)value; break;
        case QP: map->value[map->neff].qp = (Queue*)value; break;
        case SP: map->value[map->neff].sp = (Stack*)value; break;
        default:
            if (map->keytype == STRING) free(map->key[map->neff].c);
            fprintf(stderr, "Tipe Value Tidak Dikenal\n");
            exit(EXIT_FAILURE);
    }
    map->neff++;
}

void resizeMap(Map *map){
    map->capacity *=2; // ukuran map dua kali lipat;
    map->key = realloc(map->key,map->capacity * sizeof(*map->key));
    map->value = realloc(map->value,map->capacity * sizeof(*map->value));
}
void mapclear(Map* map) {
    if (map->valuetype == STRING) {
        for (int i = 0; i < map->capacity; i++) {
            free(map->value[i].c); 
        }
    }
    if (map->keytype == STRING) {
        for (int i = 0; i < map->capacity; i++) {
            free(map->key[i].c); 
        }
    }
    free(map->key);
    free(map->value);
    map->capacity = 0;
    map->capacity = 0;
}

int getMapIndex(Map *map,const void* key){
    switch (map->keytype)
    {
    case INT:
        for (int i = 0; i < map->neff; i++)
        {
            if (map->key[i].i == *(const int*)key)
            {
                return i;
            }
        }
        break;
    case STRING:
        for (int i = 0; i < map->neff; i++)
        {
            if (strcmp(map->key[i].c, *(const char**)key) == 0)
            {
                return i;
            }
        }
        break;
    default:
        printf("TIPE DATA KEY TIDAK DIDUKUNG\n");
        return -1;
        break;
    }
    return -1;
}
