// Include any necessary headers
#include <stdio.h>
#include "common.h"

int main() {
    // Your code goes here
    printf("Hello, World!\n");
    tes();

    Matrix M1;
    printf("Input Matrix 1 (rows cols then elements):\n");
    ReadMatrix(&M1);

    printf("Matrix 1:\n");
    PrintMatrix(M1);

    return 0;
}