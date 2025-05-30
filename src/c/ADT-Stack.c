#include "common.h"

// Menginisialisasi stack
void initStack(Stack *stack){
    stack->top = -1;
}
// Mengecek apakah stack kosong
boolean isEmptyStack(Stack *stack){
    return stack->top == -1;
}

// mengembalikan 1 apabila stack kosong
boolean isFullStack(Stack *stack){
    return stack->top == MAX_SIZE -1;
}

// Mengembalikan 1 (true) apabila stack penuh
void push(Stack *stack, int val){
    if (isFullStack(stack))
    {
        printf("Stack penuh\n");
        return;
    }
    stack->arr[++stack->top] = val;
}

//Menambahkan val di posisi paling atas stack
int pop (Stack *stack){
    if (isEmptyStack(stack))
    {
        printf("Stack Kosong\n");
        return -1;
    }
    int pop = stack->arr[stack->top];
    stack->top--;
    return pop;
}
// Menghapus (pop) nilai paling atas dan mengembalikannya
int peekStack(Stack *stack){
    if (isEmptyStack(stack))
    {
        printf("Stack Kosong\n");
        return -1;
    }
    
    return stack->arr[stack->top];
}

// Melakukan print pada stack
void printStack(Stack s){
    for (int i = s.top; i > -1; i--)
    {
        printf("%d",s.arr[i]);
        if (i != 0)
        {
            printf(", ");
        }else{
            printf("\n");
        }
    }
    
}
