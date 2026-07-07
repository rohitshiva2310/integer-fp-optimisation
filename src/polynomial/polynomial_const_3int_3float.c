#include <stdint.h>
#include <stdio.h> 

#define N 500
#define Repeats 2000                 // degree of polynomial
volatile uint64_t result;              // volatile variable to store final result
                                
                             // POLYNOMIAL -CONST COEFF(3 INT 3 FLOAT) VERSION
int main(){
    static uint64_t coeff_i[N];
    for (int i = 0; i < N; i++){
        coeff_i[i]  = 5;
    }

    uint64_t xi = 4;
    float xf = 4.0f;

    // pre computing powers upto x^6 where x is input value 
    uint64_t xi2 = xi * xi;         
    uint64_t xi3 = xi2 * xi;       
    uint64_t xi4 = xi2 * xi2;       
    uint64_t xi5 = xi4 * xi;        
    uint64_t xi6 = xi4 * xi2;       

    // pre computing powers upto x^6 where x is input value (in floating point representation)
    float xf2 = xf * xf;
    float xf3 = xf2 * xf;
    float xf4 = xf2 * xf2;
    float xf6 = xf4 * xf2;
   
    for (int t = 0; t < Repeats; t++){
        // initalising all 6 accumulators to 0
        uint64_t i0 = 0, i1 = 0, i2 = 0;
        float f0 = 0.0f, f1 = 0.0f, f2 = 0.0f;

        float    p_f0 = 1.0f; 
        uint64_t p_i0 = xi;      
        float    p_f1 = xf2;    
        uint64_t p_i1 = xi3;    
        float    p_f2 = xf4;    
        uint64_t p_i2 = xi5;      

        for (int i = 0; i < N; i += 6){

            if (i  < N)    f0 += p_f0 * (float)coeff_i[i];  
            if (i + 1 < N) i0 += p_i0 * coeff_i[i + 1];    // first acuumulator changed to float
            if (i + 2 < N) f1 += p_f1 * (float)coeff_i[i + 2]; 
            if (i + 3 < N) i1 += p_i1 * coeff_i[i + 3];   //  second accumulator changed to float
            if (i + 4 < N) f2 += p_f2 * (float)coeff_i[i + 4];  
            if (i + 5 < N) i2 += p_i2 * coeff_i[i + 5];  

            // at end update each power of x term with x^6 for next batch of coefficients
            p_i0 *= xi6; p_i1 *= xi6; p_i2 *= xi6; 
            p_f0 *= xf6; p_f1 *= xf6; p_f2 *= xf6;
        }

        uint64_t isum = i0 + i1 + i2 ;
        float fsum = f0 + f1 + f2;
        
        result += isum + (int)fsum;    // add up both results into final one
    }
    // printf("polynomial = %lu\n", result);
    return 0;
}  