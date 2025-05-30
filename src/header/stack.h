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

// Menambahkan val di posisi paling atas stack
void push(Stack *stack, int val);

// Menghapus (pop) nilai paling atas dan mengembalikannya
int pop (Stack *stack);

// Mengembalikan nilai paling atas pada stack
int peekStack(Stack *stack);

// Melakukan print pada stack
void printStack(Stack s);

#endif