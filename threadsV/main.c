#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "poisson_pthread.h"

#define MAX_THREADS 16

int main(int argc, char *argv[]) {
    // Parámetros por defecto
    int k = (argc > 1) ? atoi(argv[1]) : 8;
    int num_threads = (argc > 2) ? atoi(argv[2]) : 12;
    int max_iter = (argc > 3) ? atoi(argv[3]) : 198174;

    int n = (1 << k) + 1;
    double h = 1.0 / (n - 1);

    // Memoria
    double *u = calloc(n, sizeof(double));
    double *f = malloc(n * sizeof(double));
    double *u_exact = malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        double x = i * h;
        f[i] = force_term(x);
        u_exact[i] = exact_sol(x);
    }

    // Preparación de hilos
    pthread_t threads[MAX_THREADS];
    ThreadData t_data[MAX_THREADS];
    int chunk = n / num_threads;

    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    // Crear hilos
    for (int i = 0; i < num_threads; i++) {
        t_data[i].start = i * chunk;
        t_data[i].end = (i == num_threads - 1) ? n : (i + 1) * chunk;
        t_data[i].n = n;
        t_data[i].max_iter = max_iter;
        t_data[i].h = h;
        t_data[i].u = u;
        t_data[i].f = f;

        pthread_create(&threads[i], NULL, jacobi_worker, &t_data[i]);
    }

    // Esperar a que todos terminen
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &t2);
    double time = (t2.tv_sec - t1.tv_sec) + (t2.tv_nsec - t1.tv_nsec) / 1e9;

    printf("\n--- RESULTADOS PTHREADS ---\n");
    printf("Hilos: %d | k: %d | Iter: %d\n", num_threads, k, max_iter);
    printf("Error RMS: %e | Tiempo: %.4f s\n", calculate_rms_error(u, u_exact, n), time);

    free(u); free(f); free(u_exact);
    return 0;
}