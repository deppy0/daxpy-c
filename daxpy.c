#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <float.h>
#include <math.h>
#include <windows.h>
#define RUNS 30

extern void asmdaxpy(int n, double a, const double *x, const double *y, double *z);
void daxpy(int n, double a, const double *x, const double *y, double *z) {
    int i;
    for (i = 0; i < n; i++)
        z[i] = a * x[i] + y[i];
}
double random_double(double min, double max) {
    double scale = rand() / (double)RAND_MAX;
    return min + scale * (max - min);
}

double test_c(int n, double a, const double *x, const double *y, double *z) {
    LARGE_INTEGER freq, start, end;
    double total_ms;
    int i;
    total_ms = 0.0;
    QueryPerformanceFrequency(&freq);
    for (i = 0; i < RUNS; i++) {
        QueryPerformanceCounter(&start);
        daxpy(n, a, x, y, z);
        QueryPerformanceCounter(&end);
        total_ms += (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
    }
    return total_ms / RUNS;
}

double test_asm(int n, double a, const double *x, const double *y, double *z) {
    LARGE_INTEGER freq, start, end;
    double total_ms;
    int i;
    total_ms = 0.0;
    QueryPerformanceFrequency(&freq);
    for (i = 0; i < RUNS; i++) {
        QueryPerformanceCounter(&start);
        asmdaxpy(n, a, x, y, z);
        QueryPerformanceCounter(&end);
        total_ms += (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
    }
    return total_ms / RUNS;
}

void print10(const char *label, const double *z, int n) {
    int limit, i;
    limit = n < 10 ? n : 10;
    printf("%s\n", label);
    for (i = 0; i < limit; i++)
        printf("  Z[%d] = %.6f\n", i, z[i]);
}

int verify(int n, const double *z_c, const double *z_asm) {
    int err, i;
    err = 0;
    for (i = 0; i < n; i++)
        if (fabs(z_c[i] - z_asm[i]) > 1e-9)
            err++;
    return err;
}

void test_daxpy(int type) {
    // declarations
    double a, rand_dbl_min, rand_dbl_max, ms_c, ms_asm;
    double *x, *y, *z_c, *z_asm;
    int err;
    int i, len, shift;
    size_t size;
    srand((unsigned int)time(NULL));
    // identify test type
    shift = type < 0 ? 20 : type > 0 ? 26 : 24;
    // value assignments
    len = (1 << shift);
    size = len * sizeof(double);
    rand_dbl_min = 0.0;
    rand_dbl_max = 1000.0;
    a = random_double(rand_dbl_min, rand_dbl_max);
    // allocation
    printf("========Testing DAXPY with n = 2^%d...========\n\n", shift);
    printf("Allocating memory...\n");
    x = (double *)malloc(size);
    y = (double *)malloc(size);
    z_c = (double *)malloc(size);
    z_asm = (double *)malloc(size);
    if (!x || !y || !z_c || !z_asm) {
        printf("Memory allocation failed\n\n");
        free(z_asm);
        free(z_c);
        free(y);
        free(x);
        return;
    }
    for (i = 0; i < len; i++) {
        x[i] = random_double(rand_dbl_min, rand_dbl_max);
        y[i] = random_double(rand_dbl_min, rand_dbl_max);
    }
    printf("\n");
    // testing
    printf("Running DAXPY tests for C and ASM...\n\n");
    ms_c = test_c(len, a, x, y, z_c);
    print10("C", z_c, len);
    printf("[[C took an average of %.3f ms per run]]\n\n", ms_c);
    ms_asm = test_asm(len, a, x, y, z_asm);
    print10("ASM", z_asm, len);
    printf("[[ASM took an average of %.3f ms per run]]\n\n", ms_asm);
    printf("\n");
    // error check
    printf("Verifying results...\n\n");
    err = verify(len, z_c, z_asm);
    printf("Full comparison found %d errors\n\n", err);
    // freeing
    printf("Freeing allocated memory...\n\n");
    free(z_asm);
    free(z_c);
    free(y);
    free(x);
    printf("========Finished.========\n\n");
}

int main() {
    test_daxpy(-1);
    test_daxpy(0);
    test_daxpy(1);
    return 0;
}
