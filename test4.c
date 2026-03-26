/* Filename: recursive_math.c
   Type: Recursive Algorithm
   Expected Features: High Function Call Density, Low Loop Density
*/

#include <stdio.h>

// Ackermann function: Deeply recursive
// Tests stack usage and function call overhead
unsigned long ackermann(unsigned long m, unsigned long n) {
    if (m == 0) {
        return n + 1;
    }
    if (n == 0) {
        return ackermann(m - 1, 1);
    }
    return ackermann(m - 1, ackermann(m, n - 1));
}

// Fibonacci: Standard recursion test
unsigned long fib(unsigned long n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int main() {
    unsigned long m = 3;
    unsigned long n = 8; // Kept small to prevent actual crash during testing
    
    // This will generate a massive number of recursive calls
    printf("Computing Ackermann(%lu, %lu)...\n", m, n);
    unsigned long result = ackermann(m, n);
    printf("Result: %lu\n", result);

    // Secondary recursion check
    printf("Fib(30): %lu\n", fib(30));

    return 0;
}