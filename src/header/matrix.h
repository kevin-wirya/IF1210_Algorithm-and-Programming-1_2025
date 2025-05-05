/* File : matrix.h */
/* Deskripsi : Definisi ADT Matrix untuk representasi matriks dengan elemen float */
#ifndef MATRIX_H
#define MATRIX_H
#include <stdio.h>
#include "boolean.h"
#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct
{
  float data[MAX_ROWS][MAX_COLS];
  int rows;
  int cols;
} Matrix;

/*========== CONSTRUCTOR ========== */
void CreateMatrix(int rows, int cols, Matrix *M);
// Membentuk matriks M dengan ukuran rows x cols dengan nilai 0

/*========== SELECTOR ========== */
int GetRows(Matrix M);
// Mengembalikan banyak baris pada matriks M

int GetCols(Matrix M);
// Mengembalikan banyak kolom pada matriks m

float *GetElement(Matrix *M, int row, int col);
// Mengembalikan pointer ke elemen matriks yang berada pada baris dan kolom tertentu, mengembalikan NULL jika tidak valid

/* ========== MUTATOR ========== */
boolean SetElement(Matrix *M, int row, int col, float value);
/* I.S. M terdefinisi */
/* F.S. Jika row dan col valid, elemen M pada baris row dan kolom col bernilai value, mengembalikan true */
/*      Jika row atau col tidak valid, mengembalikan false */

/* =========== OPERASI BACA/TULIS =========== */
void ReadMatrix(Matrix *M);
/* I.S. M belum terdefinisi */
/* F.S. M terdefinisi dan diisi dengan nilai-nilai yang dibaca dari input */
/*      Meminta input ukuran matrix (rows, cols) hingga valid */
/*      Meminta input elemen matrix M sebanyak rows * cols */

void PrintMatrix(Matrix M);
/* I.S. M terdefinisi */
/* F.S. Seluruh elemen M tertulis ke layar dalam format matrix dengan format %.2f */
/* Baris dipisahkan oleh newline, kolom dipisahkan oleh spasi */

#endif