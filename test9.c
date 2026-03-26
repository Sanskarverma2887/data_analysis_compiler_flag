/* Filename: dead_code_trap.c
   Type: Dead Code Elimination Test
   Expected Features: High Float Density (BUT code should be deleted by compiler)
*/

#include <stdio.h>
#include <math.h>

#define ITERATIONS 5000000

void heavy_calculation() {
    double x = 0.0;
    // A massive loop with heavy math
    for (int i = 0; i < ITERATIONS; i++) {
        x += sin(i) * cos(i) + sqrt(i + 1.0);
    }
    // TRAP: 'x' is local and never returned or printed.
    // The compiler should realize this whole function does nothing observable.
}

int main() {
    printf("Starting Calculation...\n");
    
    // If optimized correctly, this takes 0.00 seconds
    heavy_calculation();
    
    printf("Finished.\n");
    return 0;
}