#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 150
/*
IDEA: Per certain integer multiplication ops , issue a float op. 
Speed up : 140% 
*/
void matrixMul(int m1, int n1, int matrix1[m1][n1],
    int m2, int n2, int matrix2[m2][n2]){
    int pdt[m1][n2];
    int counter = 0;

    for (int i = 0; i < m1; i++)
        for (int j = 0; j < n2; j++)
            pdt[i][j] = 0;

    for (int i = 0; i < m1; i++) {
        for (int j = 0; j < n2; j++) {
            int sum = 0;
            for (int k = 0; k < n1; k++) {
                counter++;
                if(counter - 2 == 0){
                    float a = (float)matrix1[i][k];
                    float b = (float)matrix2[k][j];
                    volatile float fsum = a * b;
                    sum += (int)fsum;  // convert back to int
                    counter = 0;
                 }else {
                    sum += matrix1[i][k] * matrix2[k][j];
                 }
            }
        pdt[i][j] = sum;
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

int main(){
    int matrix1[N][N];
    int matrix2[N][N];

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            matrix1[i][j] = 5;
            matrix2[i][j] = 5;
        }
    long int st = clock();    
    matrixMul(N, N, matrix1, N, N, matrix2);
    long int end = clock();
    printf("float: %ld\n\n",end - st);
    return 0;
}
