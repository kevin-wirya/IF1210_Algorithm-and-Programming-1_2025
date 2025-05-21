/* Program linked-list*/
/* Berisi berbagai fungsi dan prosedur yang dapat digunakan untuk ADT linked-list*/

//Ray Owen Martin
//13524033
//2 Mei 2025

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "common.h"

// // Definisi node


typedef struct Node{
    int value;
    struct Node *next;
} Node;

//Pe adu mekanik


//KONSTRUKTOR ************************

//Membuat node baru dengan value sebagai parameter
Node *CreateNewNode(int value){
    Node *result = (struct Node*)malloc(sizeof(Node));
    if (result == NULL){
        return NULL;
    }
    result->value = value;
    result->next = NULL;
    return result;
}

//Membuat node baru dengan menginput value dari node tersebut
Node *InputNewNode(){
    int x;
    scanf(" %d", &x);
    return (CreateNewNode(x));
}


//SELEKTOR ************************

//Mencari tail dari Node head
Node *GetTail(Node *head){
    Node *temp = head;
    while (temp->next != NULL){
        temp = temp->next;
    }
    return temp;
}

//Mencari Node dengan indeks
//indeks dianggap mulai dari 0
Node *FindNodeWithID(Node *head, int idx){
    int count = 0;
    Node *temp = head;
    while (count != idx && temp != NULL){
        count++;
        temp = temp->next;
    }
    return temp;
}

//Mengembalikan indeks dari Node yang bernilai value
//Indeks dianggap mulai dari 0
//Jika tidak ditemukan, maka dikembalikan IDX_UNDEF, yaitu -1
int FindIndex(Node *head, int value){
    int count = 0;
    Node *temp = head;
    while (temp != NULL){
        count++;
        if (temp->value == value){
            return count;
        }
        temp = temp->next;
    }
    return -1;
}


//PENGUBAH atau SETTER ************************


//VALIDATOR ************************

//Mengembalikan true jika bisa dijadikan head, false jika adalah tail
boolean possibleHead(Node *toBeChecked){
    return (toBeChecked->next != NULL);
}

//Mengembalikan true jika adalah tail, false jika bukan tail
boolean isTail(Node *toBeChecked){
    return (toBeChecked->next == NULL);
}


//DESTRUKTOR ************************

//Menghapus Node toBeDeleted
//I.S. node toBeDeleted dirujuk oleh nodeBefore.next
//F.S. nodeBefore.next merujuk pada toBeDeleted.next (skip node toBeDeleted)
//     node toBeDeleted didekonstruksi
void DeleteNode (Node *nodeBefore, Node *toBeDeleted){
    nodeBefore->next = toBeDeleted->next;
    free (toBeDeleted);
}


//BACA/TULIS ************************

//Memasukkan Node headAfter di awal (di depan headBefore)
//I.S. headBefore adalah head
//F.S. komponen next dari headAfter adalah alamat dari headBefore; headAfter menjadi head baru
void InsertHead (Node *headBefore, Node *headAfter){
    headAfter->next = headBefore;
}

//Memasukkan Node toBeInserted setelah nodeBefore
//I.S. komponen next dari nodeBefore merujuk kepada node lain (disebut nodeBefore.next)
//F.S. komponen next dari nodeBefore menjadi merujuk kepada node toBeInserted; 
//     komponen next dari toBeInserted merujuk pada nodeBefore.next
void InsertAfter (Node *nodeBefore, Node *toBeInserted){
    Node *temp = nodeBefore->next;
    nodeBefore->next = toBeInserted;
    toBeInserted->next = temp;
}

//Memasukkan Node tailAfter di paling akhir (di belakang tailBefore)
//I.S. tailBefore adalah tail
//F.S. komponen next dari tailBefore adalah alamat dari tailAfter; tailAfter menjadi tail baru
void InsertTail (Node *tailBefore, Node *tailAfter){
    tailBefore->next = tailAfter;
    tailAfter->next = NULL;
}

//Output semua nodes dari head hingga tail
//Format output:  head - n1 - n2 - n3 - tail
void PrintNode(Node *head){
    Node *temp = head;
    while (temp != NULL){
        printf("%d", temp->value);
        if (temp->next != NULL){
            printf(" - ");
        }
        temp = temp->next;
        if (temp == NULL)
        {
            printf("\n");
        }
        
    }
}


//OPERATOR RELASIONAL ************************


//OPERASI ARITMATIKA ************************


//KONVERSI ************************
//Mengkonversi array of integer menjadi array of Node
Node **ArrIntToArrNodes(int arr[], int len){
    Node **arrNodes = (Node**)malloc(len*(sizeof(*arrNodes)));
    for (int i = 0; i<len; i++){
        arrNodes[i] = CreateNewNode(arr[i]);
    }
    for (int i = 0; i<len; i++){
        if (i<len-1){
            arrNodes[i]-> next = arrNodes[i+1];
        }
    }
    return arrNodes;
}

//Mengkonversi array of Node menjadi array of int
int *ArrNodesToArrInt(Node *arrNodes[], int len){
    int *arrInt = (int *)malloc(len*sizeof(int));
    for (int i = 0; i<len; i++){
        arrInt[i] = arrNodes[i]->value;
    }
    return arrInt;
}


//OPERASI ************************

//Menghubungkan antar node
//Alamat dari Node after akan disimpan di before.next
void ConnectNodes(Node *before, Node *after){
    (before->next) = after;
}

//Menghitung banyak node dari node start hingga node end
//node start dan node end ditentukan terlebih dulu
int CountNodes(Node *start, Node *end){
    int count = 0;
    boolean foundtail = FALSE;
    Node *temp = start;
    while (!foundtail){
        count++;
        if (temp == end){
            foundtail = TRUE;
        }
        temp = temp->next;
    }
    return count;
}

//Menghitung banyak node yang tersambung dari head hingga tail
//Tail adalah node dengan komponen next = NULL
int CountAll(Node *head){
    int count = 0;
    Node *temp = head;
    while (temp != NULL){
        count++;
        temp = temp->next;
    }
    return count;
}

#endif