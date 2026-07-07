#include <stdio.h>
#include <stdint.h>
                            // 2 FLOAT 4 INTEGER  VERSION (FACTORIAL)
#define N 2900
#define Repeats 4000
#define U 8

volatile uint64_t sink;

int main(){
    for (int r = 0; r < Repeats; r++){
        uint64_t i_res1 = 1, i_res2 = 1, i_res3 = 1, i_res4 = 1;
        float f_res1 = 1.0f, f_res2 = 1.0f;
        for (uint64_t i = 1; i <= N; i += 6 * U){
            for (uint64_t k = 0; k < U; ++k){
                uint64_t b = i + 6 * k;
                if (b <= N)       i_res4 *= b ;
                if (b + 1 <= N)   i_res2 *= b + 1;
                if (b + 2 <= N)   f_res1 *= (float)(b + 2);
                if (b + 3 <= N)   i_res3 *= b + 3;
                if (b + 4 <= N)   f_res2 *= (float)(b+4);
                if (b + 5 <= N)   i_res1 *= (b + 5);
            }
        }
        uint64_t i_comb = i_res1 * i_res2 * i_res3 * i_res4;
        uint64_t out = (uint64_t)(i_comb) * (uint64_t)(f_res1 * f_res2);
        sink = out;

    }
    // printf("factorial  = %lu\n", sink);
    return 0;
}
