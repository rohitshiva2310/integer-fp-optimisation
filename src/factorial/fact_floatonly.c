#include <stdio.h>
#include <stdint.h>
                           // PURE FLOAT VERSION (FACTORIAL)
#define N 4000
#define Repeats 4000
#define U 8

volatile uint64_t result;

int main(){
    for (int r = 0; r < Repeats; r++){
        float res_1 = 1.0f, res_2 = 1.0f, res_3 = 1.0f, res_4 = 1.0f, res_5 = 1.0f, res_6 = 1.0f;
        for (uint64_t i = 1; i <= N; i += 6 * U){
            for (uint64_t k = 0; k < U; k++){
                uint64_t b = i + 6 * k;
                if (b <= N)       res_1 *= (float)b;
                if (b + 1 <= N)   res_2 *= (float)b + 1;
                if (b + 2 <= N)   res_3 *= (float)b + 2;
                if (b + 3 <= N)   res_4 *= (float)b + 3;
                if (b + 4 <= N)   res_5 *= (float)b + 4;
                if (b + 5 <= N)   res_6 *= (float)b + 5;
            }
        }
        float sink = res_1 * res_2 * res_3 * res_4 * res_5 * res_6;
        result = (int)sink;
    }
    // printf("factorial = %lu\n", result);
    return 0;
}
