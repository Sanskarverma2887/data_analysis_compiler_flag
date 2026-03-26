/* Filename: scientific_sim.c
   Type: Precision-Sensitive Math
   Expected Features: High Float Density, High Loop Density
   TRAP: -Ofast may break the logic!
*/

#include <stdio.h>
#include <math.h>

#define ITERATIONS 1000000

// Kahan Summation Algorithm
// Designed to maintain precision when adding small numbers to large numbers.
// -Ofast allows the compiler to re-associate (a + b) + c vs a + (b + c),
// which can defeat this algorithm.
double kahan_sum(double *input, int n) {
    double sum = 0.0;
    double c = 0.0; // A running compensation for lost low-order bits.
    
    for (int i = 0; i < n; i++) {
        double y = input[i] - c;
        double t = sum + y;
        // If the compiler re-orders these via -ffast-math, 'c' becomes 0 
        // and precision is lost.
        c = (t - sum) - y;
        sum = t;
    }
    return sum;
}

int main() {
    // Large array on heap would be better, but static for simple analysis
    static double data[ITERATIONS];
    
    // Fill with small values
    for(int i=0; i<ITERATIONS; i++) {
        data[i] = 1.00000000001; 
    }
    
    double result = kahan_sum(data, ITERATIONS);
    
    // We print to high precision to see if -Ofast breaks it
    printf("Sum Result: %.15f\n", result);
    
    return 0;
}