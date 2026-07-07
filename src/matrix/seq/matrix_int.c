#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 140

void matrixMul(int m1, int n1, int matrix1[m1][n1],
               int m2, int n2, int matrix2[m2][n2]) {
    int pdt[m1][n2];

    // Initialize product matrix
    for (int i = 0; i < m1; i++)
        for (int j = 0; j < n2; j++)
            pdt[i][j] = 0;

    // Pure integer arithmetic
    for (int i = 0; i < m1; i++) {
        for (int j = 0; j < n2; j++) {
            for (int k = 0; k < n1; k++) {
                pdt[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
    
    /*for(int i = 0; i < m1; i++){
        for(int j = 0; j < m2; j++){
            printf("%d ",pdt[i][j]);
        }
        printf("\n");
    }*/
    
    volatile int sink = pdt[0][0];
}

int main() {
    int matrix1[N][N];
    int matrix2[N][N];

    // Assign constant values
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            matrix1[i][j] = 5;
            matrix2[i][j] = 5;
        }
        long int st = clock();
    matrixMul(N, N, matrix1, N, N, matrix2);
    long int end = clock();
    printf("int: %ld\n\n",end - st);
    return 0;
}
