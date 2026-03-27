#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "poisson.h"

int main(int argc, char *argv[]) {
    Config cfg;
    int k = (argc > 1) ? atoi(argv[1]) : 8;
    
    cfg.n = (int)pow(2, k) + 1;
    cfg.h = 1.0 / (cfg.n - 1);
    cfg.tol = 1e-6;
    cfg.max_iter = 1000000;

    // Asignación de memoria
    double *x = malloc(cfg.n * sizeof(double));
    double *u = calloc(cfg.n, sizeof(double));
    double *u_old = malloc(cfg.n * sizeof(double));
    double *f = malloc(cfg.n * sizeof(double));
    double *u_exact = malloc(cfg.n * sizeof(double));

    // Inicialización
    for (int i = 0; i < cfg.n; i++) {
        x[i] = i * cfg.h;
        f[i] = force_term(x[i]);
        u_exact[i] = exact_sol(x[i]);
    }

    // Ejecución y cronometraje
    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    int iterations = solve_jacobi(cfg, u, u_old, f);

    clock_gettime(CLOCK_MONOTONIC, &t2);
    double time = (t2.tv_sec - t1.tv_sec) + (t2.tv_nsec - t1.tv_nsec) / 1e9;

    // Salida
    printf("Iter: %d | RMS: %e | Tiempo: %.4f s\n", 
            iterations, calculate_rms_error(u, u_exact, cfg.n), time);

    free(x); free(u); free(u_old); free(f); free(u_exact);
    return 0;
}