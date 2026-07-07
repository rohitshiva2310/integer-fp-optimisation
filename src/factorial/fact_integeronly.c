#include <stdio.h>
#include <stdint.h>
                                  // INTEGER ONLY (FACTORIAL)
#define N  2900
#define Repeats 4000
#define U 8

volatile uint64_t sink;

int main(){
    for (int r = 0; r < Repeats; r++){
        uint64_t res_1 = 1, res_2 = 1, res_3 = 1, res_4 = 1, res_5 = 1, res_6 = 1;
        for (uint64_t i = 1; i <= N; i += 6 * U){
            for (uint64_t k = 0; k < U; k++){
                uint64_t b = i + 6 * k;
                if (b <= N)       res_1 *= b;
                if (b + 1 <= N)   res_2 *= b + 1;
                if (b + 2 <= N)   res_3 *= b + 2;
                if (b + 3 <= N)   res_4 *= b + 3;
                if (b + 4 <= N)   res_5 *= b + 4;
                if (b + 5 <= N)   res_6 *= b + 5;
            }
        }
        sink = res_1 * res_2 * res_3 * res_4 * res_5 * res_6;
    }
    // printf("factorial = %lu\n", sink);
    return 0;
}
