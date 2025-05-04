#ifndef MATRIX_H
#define MATRIX_H

#define ROW_CAP 100
#define COL_CAP 100

typedef struct {
    int mem[ROW_CAP][COL_CAP];
    int rowEff;
    int colEff;
} Matrix;

/* Konstruktor */
void CreateMatrix(int rows, int cols, Matrix *m);

/* Selektor */
int GetElmt(Matrix m, int i, int j);
void SetElmt(Matrix *m, int i, int j, int val);

/* Fungsi Utility */
void DisplayMatrix(Matrix m);
Matrix TransposeMatrix(Matrix m);

#endif
