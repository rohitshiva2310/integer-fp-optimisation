#include <stdio.h>
#include <stdint.h>
#define N 500                           // degree of polynomial
#define Repeats 2000
volatile uint64_t result;                // volatile variable to store final result

                              // POLYNOMIAL- CONST COEFF(6 FLOAT) VERSION
int main(){
    static uint64_t coeff[N];
    for (int i = 0; i < N; i++){          // all coefficients are kept as a single constant
        coeff[i] = 5;
    }
    // pre computing powers upto x^6 where x is input value 
    float  xf = 4.0f;
    float xf2 = xf * xf;
    float xf3 = xf2 * xf;
    float xf4 = xf2 * xf2;
    float xf6 = xf4 * xf2;

    for (int t = 0; t < Repeats; t++){
        float a0=0.0f,a1=0.0f,a2=0.0f,a3=0.0f,a4=0.0f,a5=0.0f;      // initialise all 6 accumulators to 0 
        float p0 = 1.0f;              
        float p1 = xf;               
        float p2 = xf2;              
        float p3 = xf3;              
        float p4 = xf4;             
        float p5 = xf4 * xf;          
        for (int i = 0; i < N; i += 6){
            // mutliplying each term with its coefficient
            if (i+0 < N) a0 += p0 * (float)coeff[i+0];
            if (i+1 < N) a1 += p1 * (float)coeff[i+1];
            if (i+2 < N) a2 += p2 * (float)coeff[i+2];
            if (i+3 < N) a3 += p3 * (float)coeff[i+3];
            if (i+4 < N) a4 += p4 * (float)coeff[i+4];
            if (i+5 < N) a5 += p5 * (float)coeff[i+5];
            // at end update each power of x term with x^6 for next batch of coefficients
            p0 *= xf6; p1 *= xf6; p2 *= xf6;
            p3 *= xf6; p4 *= xf6; p5 *= xf6;
        }
         float ans = (a0+a1+a2+a3+a4+a5);    // at last add up all 6 accumulators to result
         result    = (int)ans;
    }
    // printf("polynomial = %lu\n", result);
    return 0;
}
