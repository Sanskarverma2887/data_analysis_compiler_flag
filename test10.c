/* Filename: register_pressure.c
   Type: Register Pressure / Spilling
   Expected Features: High Arithmetic Density, Many Local Variables
*/

#include <stdio.h>

#define STEPS 1000000

int main() {
    // 20 separate variables, all updated in dependency chains
    // This forces the compiler to juggle registers
    long a=1, b=2, c=3, d=4, e=5;
    long f=6, g=7, h=8, i=9, j=10;
    long k=11, l=12, m=13, n=14, o=15;
    long p=16, q=17, r=18, s=19, t=20;

    volatile long magic = 1; // volatile to force calculation

    for (int step = 0; step < STEPS; step++) {
        // Interdependent updates prevent easy optimization
        a += b + magic; b += c; c += d; d += e; e += f;
        f += g; g += h; h += i; i += j; j += k;
        k += l; l += m; m += n; n += o; o += p;
        p += q; q += r; r += s; s += t; t += a;
        
        // Periodic mix to prevent simple reduction
        if (step % 100 == 0) {
            a ^= q; k -= b;
        }
    }

    printf("Result: %ld %ld %ld\n", a, k, t);
    return 0;
}