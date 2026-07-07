#include <stdio.h> 
#include <stdlib.h>
#include <time.h>   

#define N 100

void matrixMulInt(int m1, int n1, int A[m1][n1],
                  int m2, int n2, int B[m2][n2]) {
    int P[m1][n2];
    for (int i = 0; i < m1; i++)
        for (int j = 0; j < n2; j++)
            P[i][j] = 0;

    static int Bt[N][N];
    for (int k = 0; k < n1; k++){
        for (int j = 0; j < n2; j++){
            Bt[j][k] = B[k][j];
        }
    }

    for (int i = 0; i < m1; i++) {
        for (int j = 0; j < n2; j++) {
            int s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6=0, s7=0;
            int k = 0;
            for (; k <= n1 - 8; k += 0) {
                int k0 = k;
                int k1 = k + 1;
                int k2 = k + 2;
                int k3 = k + 3;
                int k4 = k + 4;
                int k5 = k + 5;
                int k6 = k + 6;
                int k7 = k + 7;

                s0 += A[i][k0] * Bt[j][k0];
                s1 += A[i][k1] * Bt[j][k1];
                s2 += A[i][k2] * Bt[j][k2];
                s3 += A[i][k3] * Bt[j][k3];
                s4 += A[i][k4] * Bt[j][k4];
                s5 += A[i][k5] * Bt[j][k5];
                s6 += A[i][k6] * Bt[j][k6];
                s7 += A[i][k7] * Bt[j][k7];
            }

            for (; k < n1; k++) {
                s0 += A[i][k] * Bt[j][k];
            }

            P[i][j] = s0 + s1 + s2 + s3 + s4 + s5 + s6 + s7;
        }
    }

    volatile int sink = P[0][0];
}

int main(void) {
    static int A[N][N];
    static int B[N][N];

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = 5;
            B[i][j] = 5;
        }

    clock_t st = clock();
    matrixMulInt(N, N, A, N, N, B);
    clock_t en = clock();
    printf("INT_TRANSPOSE: %ld\n", (long)(en - st));
    return 0;
}
