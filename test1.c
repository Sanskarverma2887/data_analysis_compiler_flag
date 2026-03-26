/* Filename: matrix_compute.c
   Type: Computational Kernel
   Expected Features: High Float Density, High Loop Density
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 500

void matrix_multiply(double A[N][N], double B[N][N], double C[N][N]) {
    // High Loop Density: Triple nested loop
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            double sum = 0.0;
            // High Array Access Density and Float Density inside inner loop
            for (int k = 0; k < N; k++) {
                sum += A[i][k] * B[k][j]; 
            }
            C[i][j] = sum;
        }
    }
}

void initialize_matrix(double mat[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            mat[i][j] = ((double)rand() / RAND_MAX) * 10.0;
        }
    }
}

int main() {
    // Allocation on heap to avoid stack overflow, but passing as static formatting for simplicity in analysis
    static double A[N][N];
    static double B[N][N];
    static double C[N][N];

    srand(time(NULL));
    
    initialize_matrix(A);
    initialize_matrix(B);

    clock_t start = clock();
    matrix_multiply(A, B, C);
    clock_t end = clock();

    printf("Matrix Multiplication Complete. Time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    
    // Validating one element to prevent Dead Code Elimination
    printf("Check: %f\n", C[0][0]);

    return 0;
}