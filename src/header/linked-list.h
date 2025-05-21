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
Node *CreateNewNode(int value);

//Membuat node baru dengan menginput value dari node tersebut
Node *InputNewNode();


//SELEKTOR ************************

//Mencari tail dari Node head
Node *GetTail(Node *head);

//Mencari Node dengan indeks
//indeks dianggap mulai dari 0
Node *FindNodeWithID(Node *head, int idx);

//Mengembalikan indeks dari Node yang bernilai value
//Indeks dianggap mulai dari 0
//Jika tidak ditemukan, maka dikembalikan IDX_UNDEF, yaitu -1
int FindIndex(Node *head, int value);


//PENGUBAH atau SETTER ************************


//VALIDATOR ************************

//Mengembalikan true jika bisa dijadikan head, false jika adalah tail
boolean possibleHead(Node *toBeChecked);

//Mengembalikan true jika adalah tail, false jika bukan tail
boolean isTail(Node *toBeChecked);


//DESTRUKTOR ************************

//Menghapus Node toBeDeleted
//I.S. node toBeDeleted dirujuk oleh nodeBefore.next
//F.S. nodeBefore.next merujuk pada toBeDeleted.next (skip node toBeDeleted)
//     node toBeDeleted didekonstruksi
void DeleteNode (Node *nodeBefore, Node *toBeDeleted);


//BACA/TULIS ************************

//Memasukkan Node headAfter di awal (di depan headBefore)
//I.S. headBefore adalah head
//F.S. komponen next dari headAfter adalah alamat dari headBefore; headAfter menjadi head baru
void InsertHead (Node *headBefore, Node *headAfter);

//Memasukkan Node toBeInserted setelah nodeBefore
//I.S. komponen next dari nodeBefore merujuk kepada node lain (disebut nodeBefore.next)
//F.S. komponen next dari nodeBefore menjadi merujuk kepada node toBeInserted; 
//     komponen next dari toBeInserted merujuk pada nodeBefore.next
void InsertAfter (Node *nodeBefore, Node *toBeInserted);

//Memasukkan Node tailAfter di paling akhir (di belakang tailBefore)
//I.S. tailBefore adalah tail
//F.S. komponen next dari tailBefore adalah alamat dari tailAfter; tailAfter menjadi tail baru
void InsertTail (Node *tailBefore, Node *tailAfter);

//Output semua nodes dari head hingga tail
//Format output:  head - n1 - n2 - n3 - tail
void PrintNode(Node *head);



//OPERATOR RELASIONAL ************************


//OPERASI ARITMATIKA ************************


//KONVERSI ************************
//Mengkonversi array of integer menjadi array of Node
Node **ArrIntToArrNodes(int arr[], int len);

//Mengkonversi array of Node menjadi array of int
int *ArrNodesToArrInt(Node *arrNodes[], int len);


//OPERASI ************************

//Menghubungkan antar node
//Alamat dari Node after akan disimpan di before.next
void ConnectNodes(Node *before, Node *after);

//Menghitung banyak node dari node start hingga node end
//node start dan node end ditentukan terlebih dulu
int CountNodes(Node *start, Node *end);

//Menghitung banyak node yang tersambung dari head hingga tail
//Tail adalah node dengan komponen next = NULL
int CountAll(Node *head);

#endif