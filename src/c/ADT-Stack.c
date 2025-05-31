#include "common.h"

// Menginisialisasi stack
void initStack(Stack *stack){
    stack->top = -1;
}
// Mengembalikan 1 apabila stack kosong
boolean isEmptyStack(Stack *stack){
    return stack->top == -1;
}

// Mengembalikan 1 (true) apabila stack penuh
boolean isFullStack(Stack *stack){
    return stack->top == MAX_SIZE -1;
}

// Membandingkan banyak elemen dari dua buah stack
boolean isEqualSizeStack(Stack s1, Stack s2){
    int count_s1 = 0, count_s2 = 0;
    while(!isEmptyStack(&s1)){
        pop(&s1);
        count_s1++;
    }
    while(!isEmptyStack(&s2)){
        pop(&s2);
        count_s2++;
    }
    return (count_s1 == count_s2);
}

// Membandingkan dua stack dari bawah ke atas
boolean compareStacksBottomToTop(Stack s1, Stack s2) {
    if (s1.top != s2.top) return FALSE; // Panjang berbeda

    Stack temp1 = reverseStack(s1);
    Stack temp2 = reverseStack(s2);

    while (!isEmptyStack(&temp1) && !isEmptyStack(&temp2)) {
        if (pop(&temp1) != pop(&temp2)) {
            return FALSE;
        }
    }

    return TRUE;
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
int pop(Stack *stack){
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

Stack copyStack(Stack sumber){
    Stack s;
    initStack(&s);
    while (!isEmptyStack(&sumber)){
        push(&s, pop(&sumber));
    }
    return s;
}

Stack reverseStack(Stack s) {
    Stack reversed;
    initStack(&reversed);

    // Temp stack untuk membalik
    Stack temp;
    initStack(&temp);

    // Simpan semua elemen dari s ke temp (tanpa mengubah s)
    Stack copy = copyStack(s);
    while (!isEmptyStack(&copy)) {
        push(&temp, pop(&copy));
    }

    // Masukkan kembali ke reversed (stack hasil akhir)
    while (!isEmptyStack(&temp)) {
        push(&reversed, pop(&temp));
    }

    return reversed;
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
