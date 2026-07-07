#include <stdio.h>
#include <stdint.h>
#define N 5000                           // degree of polynomial
#define Repeats 2000
volatile uint64_t result;                // volatile variable to store final result

                                  // POLYNOMIAL _CONST COEFF(INTEGER ONLY VERSION)
                                  
int main(){
    static uint64_t coeff[N];
    for (int i = 0; i < N; i++){          // all coefficients are kept as a single constant
        coeff[i] = 5;
    }
    // pre computing powers upto x^6 where x is input value 
    uint64_t x = 4;
    uint64_t x2 = x * x;
    uint64_t x3 = x2 * x;
    uint64_t x4 = x2 * x2;
    uint64_t x6 = x4 * x2;   

    for (int t = 0; t < Repeats; t++){
        uint64_t a0=0,a1=0,a2=0,a3=0,a4=0,a5=0;      // initialise all 6 accumulators to 0 
        uint64_t p0 = 1;              
        uint64_t p1 = x;               
        uint64_t p2 = x2;              
        uint64_t p3 = x3;              
        uint64_t p4 = x4;             
        uint64_t p5 = x4 * x;          
        for (int i = 0; i < N; i += 6){
            // mutliplying each term with its coefficient
            if (i+0 < N) a0 += p0 * coeff[i+0];
            if (i+1 < N) a1 += p1 * coeff[i+1];
            if (i+2 < N) a2 += p2 * coeff[i+2];
            if (i+3 < N) a3 += p3 * coeff[i+3];
            if (i+4 < N) a4 += p4 * coeff[i+4];
            if (i+5 < N) a5 += p5 * coeff[i+5];
            // at end update each power of x term with x^6 for next batch of coefficients
            p0 *= x6; p1 *= x6; p2 *= x6;
            p3 *= x6; p4 *= x6; p5 *= x6;
        }
         result += (a0+a1+a2+a3+a4+a5);    // at last add up all 6 accumulators to result
    }
    // printf("polynomial = %lu\n", result);
    return 0;
}
