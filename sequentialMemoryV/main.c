#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "poisson_opt.h"

int main(int argc, char *argv[]) {
    int k = (argc > 1) ? atoi(argv[1]) : 8;
    int nk = (1 << k) + 1; // 2^k + 1
    double a = 0.0, b = 1.0, h = (b - a) / (nk - 1);
    double tol = 1e-6;

    // Buffers para técnica de doble buffer
    double *u = (double *)calloc(nk, sizeof(double));
    double *u_new = (double *)calloc(nk, sizeof(double));
    double *f = (double *)malloc(nk * sizeof(double));
    double *u_exact = (double *)malloc(nk * sizeof(double));

    setup_problem(nk, a, h, f, u_exact);
    apply_boundary(nk, u, f);
    apply_boundary(nk, u_new, f);

    clock_t start = clock();
    int iterations = jacobi_optimized(nk, u, u_new, f, h, tol);
    clock_t end = clock();

    // Como en jacobi_optimized hicimos swaps de punteros locales,
    // si el número de iteraciones es impar, la solución final quedó en 'u_new'
    double *final_u = (iterations % 2 != 0) ? u_new : u;

    printf("\n--- RESULTADOS (OPTIMIZADO) ---\n");
    printf("Iteraciones: %d\n", iterations);
    printf("Error RMS:   %e\n", compute_error(nk, final_u, u_exact));
    printf("Tiempo:      %f s\n", (double)(end - start) / CLOCKS_PER_SEC);

    free(u); free(u_new); free(f); free(u_exact);
    return 0;
}