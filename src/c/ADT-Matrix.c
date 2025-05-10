#include "common.h"

void createMatrix(int rows, int cols, Matrix *M){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            M->data[i][j] = 0;
        }
    }
    M->rows = rows;
    M->cols = cols;
}

int getRows(Matrix M){
    return M.rows;
}

int getCols(Matrix M){
    return M.cols;
}

float *getElement(Matrix *M, int row, int col){
    if(row >= 0 && row < M->rows && col < M->cols && col >= 0){
        return &(M->data[row][col]);
    } else {
        return NULL;
    }
}

boolean setElement(Matrix *M, int row, int col, float value){
    if(row >= 0 && row < M->rows && col >= 0 && col < M->cols){
        M->data[row][col] = value;
        return TRUE;
    } else { 
        return FALSE;
    }
}

void readMatrix(Matrix *M){
    int rows = -1, cols = -1;
    while(rows <= 0 || rows >= MAX_ROWS || cols <= 0 || cols >= MAX_COLS){
        scanf("%d %d", &rows, &cols);
    }
    createMatrix(rows, cols, M);
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            scanf("%f", &(M->data[i][j]));
        }
    }
}

void printMatrix(Matrix M){
    for(int i = 0; i < M.rows; i++){
        for(int j = 0; j < M.cols; j++){
            if(j != 0){
                printf(" ");
            }
            printf("%.2f", M.data[i][j]);
        }
        printf(" \n");
    }
}