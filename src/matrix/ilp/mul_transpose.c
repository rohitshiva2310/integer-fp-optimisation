#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

void matrixMulHybrid(int m1, int n1, int A[m1][n1],
                     int m2, int n2, int B[m2][n2]) {
    int pdt[m1][n2];
    for (int i = 0; i < m1; i++)
        for (int j = 0; j < n2; j++)
            pdt[i][j] = 0;
    static int Bt[N][N];
    for (int k = 0; k < n1; k++){
        for (int j = 0; j < n2; j++){
            Bt[j][k] = B[k][j];
        }
    }  
    for (int i = 0; i < m1; i++) {
        for (int j = 0; j < n2; j++) {

            int s0 = 0, s1 = 0, s2 = 0, s3 = 0,s4 = 0, s5 = 0;
            float f1 = 0.0f, f2=0.0f;
            int k = 0;

            for (; k <= n1 - 8; k += 8) {
                int i0 = k;
                int i1 = k + 1;
                int i2 = k + 2;
                int i3 = k + 3;
                int i4 = k + 4;
                int i5 = k + 5;
                int i6 = k + 6;
                int i7 = k + 7;
                s0 += A[i][i0] * Bt[j][i0];
                s1 += A[i][i1] * Bt[j][i1];
                s2 += A[i][i2] * Bt[j][i2];
                s3 += A[i][i3] * Bt[j][i3];
                s4 += A[i][i4] * Bt[j][i4];
                s5 += A[i][i5] * Bt[j][i5];
                {
                    float fa = (float)A[i][i6];
                    float fb = (float)Bt[j][i6];
                    f1 += fa * fb;
                }
                {
                    float fa = (float)A[i][i7];
                    float fb = (float)Bt[j][i7];
                    f2 += fa * fb;
                }
            }
            for (; k < n1; k++) {
                s0 += A[i][k] * Bt[j][k];
            }

            int isum = s0 + s1 + s2 +s3 +s4 +s5 ;
            int fpart = f1 + f2;
            pdt[i][j] = isum + (int)fpart;
        }
    }
    volatile int sink = pdt[0][0];
    (void)sink;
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
    matrixMulHybrid(N, N, A, N, N, B);
    clock_t en = clock();
    printf("HYBRID: %ld\n", (long)(en - st));
    return 0;
}
