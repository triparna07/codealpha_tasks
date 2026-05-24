#include <stdio.h>

#define MAX 10


void inputMatrix(int matrix[MAX][MAX], int rows, int cols);
void displayMatrix(int matrix[MAX][MAX], int rows, int cols);
void addMatrix(int A[MAX][MAX], int B[MAX][MAX], int rows, int cols);
void multiplyMatrix(int A[MAX][MAX], int B[MAX][MAX], int r1, int c1, int c2);
void transposeMatrix(int matrix[MAX][MAX], int rows, int cols);

int main() {
    int A[MAX][MAX], B[MAX][MAX];
    int r1, c1, r2, c2;

    
    printf("Enter rows and columns of Matrix A: ");
    scanf("%d %d", &r1, &c1);

    
    printf("Enter elements of Matrix A:\n");
    inputMatrix(A, r1, c1);

    
    printf("Enter rows and columns of Matrix B: ");
    scanf("%d %d", &r2, &c2);

    
    printf("Enter elements of Matrix B:\n");
    inputMatrix(B, r2, c2);

    
    if(r1 == r2 && c1 == c2) {
        printf("\nMatrix Addition:\n");
        addMatrix(A, B, r1, c1);
    } else {
        printf("\nMatrix Addition not possible.\n");
    }

    
    if(c1 == r2) {
        printf("\nMatrix Multiplication:\n");
        multiplyMatrix(A, B, r1, c1, c2);
    } else {
        printf("\nMatrix Multiplication not possible.\n");
    }

    
    printf("\nTranspose of Matrix A:\n");
    transposeMatrix(A, r1, c1);

    return 0;
}


void inputMatrix(int matrix[MAX][MAX], int rows, int cols) {
    int i, j;

    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
}


void displayMatrix(int matrix[MAX][MAX], int rows, int cols) {
    int i, j;

    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}


void addMatrix(int A[MAX][MAX], int B[MAX][MAX], int rows, int cols) {
    int result[MAX][MAX];
    int i, j;

    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            result[i][j] = A[i][j] + B[i][j];
        }
    }

    displayMatrix(result, rows, cols);
}


void multiplyMatrix(int A[MAX][MAX], int B[MAX][MAX], int r1, int c1, int c2) {
    int result[MAX][MAX];
    int i, j, k;

    
    for(i = 0; i < r1; i++) {
        for(j = 0; j < c2; j++) {
            result[i][j] = 0;
        }
    }

    
    for(i = 0; i < r1; i++) {
        for(j = 0; j < c2; j++) {
            for(k = 0; k < c1; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    displayMatrix(result, r1, c2);
}


void transposeMatrix(int matrix[MAX][MAX], int rows, int cols) {
    int transpose[MAX][MAX];
    int i, j;

    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }

    displayMatrix(transpose, cols, rows);
}