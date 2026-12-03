// BEMBO, Natalie Marielle G. 
// LBYARCH S30G
// SAXPY (A*X + Y) Kernel
// SAXPY (A*X + Y) Kernel

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <windows.h>

#define NUM_RUNS 30

// External x86-64 assembly kernel !!
extern void saxpy_asm(int n, float A, const float* X, const float* Y, float* Z);

// C SAXPY kernel: Z[i] = A * X[i] + Y[i] !!
void saxpy_c(int n, float A, const float* X, const float* Y, float* Z) {
    for (int i = 0; i < n; i++) {
        Z[i] = A * X[i] + Y[i];
    }
}

void print_first_ten(const char* label, const float* Z, int n) {
    int limit = (n < 10) ? n : 10;
    printf("%s (First %d elements):\n  ", label, limit);
    for (int i = 0; i < limit; i++) {
        printf("%.4f", Z[i]);
        if (i < limit - 1) printf(", ");
    }
    printf("\n");
}

void run_example_sanity_check(void) {
    int n = 3;
    float A = 2.0f;
    float X[] = { 1.0f, 2.0f, 3.0f };
    float Y[] = { 11.0f, 12.0f, 13.0f };
    float Z_c[3] = { 0 };
    float Z_asm[3] = { 0 };

    saxpy_c(n, A, X, Y, Z_c);
    saxpy_asm(n, A, X, Y, Z_asm);

    printf("[Sanity Check] A=2.0, X={1,2,3}, Y={11,12,13}\n\n");
    print_first_ten("C", Z_c, n);
    print_first_ten("x86-64", Z_asm, n);
}

// !!
void benchmark_size(int exponent) {
    int n = 1 << exponent;
    size_t bytes = (size_t)n * sizeof(float);

    printf("\n------------------------------------------------------------\n");
    printf("\nVector Size: n = 2^%d (%d elements, %.2f MB per vector)\n",
        exponent, n, (double)bytes / (1024.0 * 1024.0));

    float* X = (float*)malloc(bytes);
    float* Y = (float*)malloc(bytes);
    float* Z_c = (float*)malloc(bytes);
    float* Z_asm = (float*)malloc(bytes);

    if (!X || !Y || !Z_c || !Z_asm) {
        printf("ERROR: Memory allocation failed for n = 2^%d (needs ~%.2f GB RAM).\n",
            exponent, (4.0 * (double)bytes) / (1024.0 * 1024.0 * 1024.0));
        printf("Reduce the largest exponent to 28 or 29 in main().\n\n");
        free(X); free(Y); free(Z_c); free(Z_asm);
        return;
    }

    // Initialize scalar A and vectors X, Y with random single-precision floats
    printf("Initializing vectors...\n");
    float A = ((float)rand() / (float)RAND_MAX) * 10.0f;
    for (int i = 0; i < n; i++) {
        X[i] = ((float)rand() / (float)RAND_MAX) * 100.0f;
        Y[i] = ((float)rand() / (float)RAND_MAX) * 100.0f;
    }

    // !!
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);

    // Benchmark C Kernel (30 runs, kernel only) !!
    double total_ms_c = 0.0;
    for (int r = 0; r < NUM_RUNS; r++) {
        QueryPerformanceCounter(&start);
        saxpy_c(n, A, X, Y, Z_c);
        QueryPerformanceCounter(&end);
        total_ms_c += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
    }
    double avg_ms_c = total_ms_c / NUM_RUNS;

    // Benchmark x86-64 Assembly Kernel (30 runs, kernel only) !!
    double total_ms_asm = 0.0;
    for (int r = 0; r < NUM_RUNS; r++) {
        QueryPerformanceCounter(&start);
        saxpy_asm(n, A, X, Y, Z_asm);
        QueryPerformanceCounter(&end);
        total_ms_asm += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
    }
    double avg_ms_asm = total_ms_asm / NUM_RUNS;

    // Correctness Check (C as sanity check answer key) !!
    int error_count = 0;
    for (int i = 0; i < n; i++) {
        if (fabsf(Z_c[i] - Z_asm[i]) > 1e-5f) {
            error_count++;
        }
    }

    // Display Outputs
    printf("Scalar A = %.4f\n\n", A);

    print_first_ten("C", Z_c, n);
    printf("Average Execution Time (%d runs): %.4f ms\n", NUM_RUNS, avg_ms_c);
    printf("Sanity check reference generated.\n\n");

    print_first_ten("x86-64", Z_asm, n);
    printf("Average Execution Time (%d runs): %.4f ms\n", NUM_RUNS, avg_ms_asm);
    if (error_count == 0) {
        printf("Correctness Check: PASS! 0 errors out of %d elements.\n", n);
    }
    else {
        printf("Correctness Check: FAILED! %d mismatches found.\n\n", error_count);
    }

    //!!
    free(X);
    free(Y);
    free(Z_c);
    free(Z_asm);
}

int main(void) {
    srand((unsigned int)time(NULL));

    run_example_sanity_check();

    // Change 30 to 28 or 29 if your machine has <= 16 GB RAM
    int exponents[] = { 20, 24, 28 };
    int count = sizeof(exponents) / sizeof(exponents[0]);

    for (int i = 0; i < count; i++) {
        benchmark_size(exponents[i]);
    }

    return 0;
}