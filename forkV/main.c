#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include "poisson_fork.h"

#define MAX_PROCESSES 16

int main(int argc, char *argv[]) {
    int k = (argc > 1) ? atoi(argv[1]) : 8;
    int num_proc = (argc > 2) ? atoi(argv[2]) : 2;
    int max_iter = (argc > 3) ? atoi(argv[3]) : 198174;

    int n = (1 << k) + 1;
    double h = 1.0 / (n - 1);

    // Reserva de MEMORIA COMPARTIDA (mmap)
    // Esto es vital: permite que los procesos vean los cambios de los demás
    double *u = mmap(NULL, n * sizeof(double), PROT_READ | PROT_WRITE, 
                     MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *f = mmap(NULL, n * sizeof(double), PROT_READ | PROT_WRITE, 
                     MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    double *u_exact = malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        u[i] = 0.0;
        f[i] = force_term(i * h);
        u_exact[i] = exact_sol(i * h);
    }

    int chunk = n / num_proc;
    pid_t pids[MAX_PROCESSES];

    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    // Creación de procesos
    for (int p = 0; p < num_proc; p++) {
        int start = p * chunk;
        int end = (p == num_proc - 1) ? n : (p + 1) * chunk;

        pid_t pid = fork();
        if (pid == 0) {
            // Código del HIJO
            run_worker(start, end, n, max_iter, h, u, f);
            exit(0); // El hijo debe morir aquí para no seguir el bucle
        } else {
            // Código del PADRE
            pids[p] = pid;
        }
    }

    // El padre espera a todos los hijos
    for (int p = 0; p < num_proc; p++) {
        waitpid(pids[p], NULL, 0);
    }

    clock_gettime(CLOCK_MONOTONIC, &t2);
    double time = (t2.tv_sec - t1.tv_sec) + (t2.tv_nsec - t1.tv_nsec) / 1e9;

    printf("\n--- RESULTADOS FORK (PROCESOS) ---\n");
    printf("Procesos: %d | k: %d | Tiempo: %.4f s\n", num_proc, k, time);
    printf("Error RMS: %e\n", calculate_rms_error(u, u_exact, n));

    // Liberar memoria compartida y normal
    munmap(u, n * sizeof(double));
    munmap(f, n * sizeof(double));
    free(u_exact);

    return 0;
}