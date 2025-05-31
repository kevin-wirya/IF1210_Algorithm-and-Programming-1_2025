#ifndef STACK_H
#define STACK_H

#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];  
    int top;        
} Stack;  

// inisialisasi stack
void initStack(Stack *stack);

// mengembalikan 1 apabila stack kosong
boolean isEmptyStack(Stack *stack);

// Mengembalikan 1 (true) apabila stack penuh
boolean isFullStack(Stack *stack);

// Membandingkan banyak elemen dari dua buah stack
boolean isEqualSizeStack(Stack s1, Stack s2);

// Membandingkan dua stack dari bawah ke atas
boolean compareStacksBottomToTop(Stack s1, Stack s2);
// Menambahkan val di posisi paling atas stack
void push(Stack *stack, int val);

// Menghapus (pop) nilai paling atas dan mengembalikannya
int pop(Stack *stack);

// Mengembalikan nilai paling atas pada stack
int peekStack(Stack *stack);

// Menyalin stack
Stack copyStack(Stack sumber);

// Membalikkan stack
Stack reverseStack(Stack s);

// Melakukan print pada stack
void printStack(Stack s);

#endif