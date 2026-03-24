#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>

#define MAX_PROCESSES 16

// ================= GLOBAL =================

int n;
double h;
int max_iter = 198174;

double *u;
double *f;

// ================= FUNCIONES =================

double exact(double x) {
    return x * (x - 1.0) * exp(x);
}

double force(double x) {
    return -x * (x + 3.0) * exp(x);
}

// ================= WORKER =================

void worker(int start, int end) {

    for (int it = 0; it < max_iter; it++) {

        for (int i = start; i < end; i++) {

            if (i > 0 && i < n - 1) {

                u[i] =
                    0.5 * (u[i - 1] + u[i + 1] + h * h * f[i]);
            }
        }
    }
}

// ================= UTIL =================

double rms_error(double *a, double *b, int n) {

    double sum = 0.0;

    for (int i = 0; i < n; i++) {

        double d = a[i] - b[i];
        sum += d * d;
    }

    return sqrt(sum / n);
}

// ================= MAIN =================

int main(int argc, char *argv[]) {

    int k = 8;
    int num_proc = 2;

    if (argc > 1)
        k = atoi(argv[1]);

    if (argc > 2)
        num_proc = atoi(argv[2]);

    if (argc > 3)
        max_iter = atoi(argv[3]);

    n = pow(2, k) + 1;

    double a = 0.0, b = 1.0;
    h = (b - a) / (n - 1);

    // ================= MEMORIA COMPARTIDA =================

    u = mmap(NULL, n * sizeof(double),
             PROT_READ | PROT_WRITE,
             MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    f = mmap(NULL, n * sizeof(double),
             PROT_READ | PROT_WRITE,
             MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    double *x = malloc(n * sizeof(double));
    double *u_exact = malloc(n * sizeof(double));

    // setup
    for (int i = 0; i < n; i++) {

        x[i] = a + i * h;
        f[i] = force(x[i]);
        u_exact[i] = exact(x[i]);
        u[i] = 0.0;
    }

    // fronteras
    u[0] = 0.0;
    u[n - 1] = 0.0;

    int chunk = n / num_proc;

    pid_t pids[MAX_PROCESSES];

    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    // ================= FORK =================

    for (int p = 0; p < num_proc; p++) {

        int start = p * chunk;
        int end = (p == num_proc - 1) ? n : (p + 1) * chunk;

        pid_t pid = fork();

        if (pid == 0) {
            // hijo
            worker(start, end);
            exit(0);
        } else {
            pids[p] = pid;
        }
    }

    // ================= WAIT =================

    for (int p = 0; p < num_proc; p++) {
        waitpid(pids[p], NULL, 0);
    }

    clock_gettime(CLOCK_MONOTONIC, &t2);

    double time =
        (t2.tv_sec - t1.tv_sec) +
        (t2.tv_nsec - t1.tv_nsec) / 1e9;

    double err = rms_error(u, u_exact, n);

    printf("\n--- RESULTADOS ---\n");
    printf("Procesos: %d\n", num_proc);
    printf("k: %d\n", k);
    printf("Grid size: %d\n", n);
    printf("Iteraciones: %d\n", max_iter);
    printf("Error RMS: %e\n", err);
    printf("Tiempo: %f segundos\n", time);

    // liberar memoria compartida
    munmap(u, n * sizeof(double));
    munmap(f, n * sizeof(double));

    free(x);
    free(u_exact);

    return 0;
}