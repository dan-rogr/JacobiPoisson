#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 16

// ================= GLOBAL =================

int n;
double h;
int max_iter = 198174;   // iteraciones fijas (clave)

double *u;
double *f;

int num_threads = 12;

// ================= FUNCIONES =================

double exact(double x) {
    return x * (x - 1.0) * exp(x);
}

double force(double x) {
    return -x * (x + 3.0) * exp(x);
}

// ================= THREAD DATA =================

typedef struct {
    int start;
    int end;
} thread_data;

// ================= THREAD =================

void *worker(void *arg) {

    thread_data *data = (thread_data *)arg;

    int start = data->start;
    int end = data->end;

    for (int it = 0; it < max_iter; it++) {

        for (int i = start; i < end; i++) {

            if (i > 0 && i < n - 1) {

                u[i] =
                    0.5 * (u[i - 1] + u[i + 1] + h * h * f[i]);
            }
        }
    }

    return NULL;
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

    if (argc > 1)
        k = atoi(argv[1]);

    if (argc > 2)
        num_threads = atoi(argv[2]);

    if (argc > 3)
        max_iter = atoi(argv[3]);

    n = pow(2, k) + 1;

    double a = 0.0, b = 1.0;

    h = (b - a) / (n - 1);

    double *x = malloc(n * sizeof(double));
    u = calloc(n, sizeof(double));
    f = malloc(n * sizeof(double));
    double *u_exact = malloc(n * sizeof(double));

    // setup
    for (int i = 0; i < n; i++) {

        x[i] = a + i * h;
        f[i] = force(x[i]);
        u_exact[i] = exact(x[i]);
    }

    // fronteras
    u[0] = 0.0;
    u[n - 1] = 0.0;

    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    int chunk = n / num_threads;

    struct timespec t1, t2;

    clock_gettime(CLOCK_MONOTONIC, &t1);

    for (int i = 0; i < num_threads; i++) {

        data[i].start = i * chunk;
        data[i].end =
            (i == num_threads - 1) ? n : (i + 1) * chunk;

        pthread_create(
            &threads[i],
            NULL,
            worker,
            &data[i]
        );
    }

    for (int i = 0; i < num_threads; i++)
        pthread_join(threads[i], NULL);

    clock_gettime(CLOCK_MONOTONIC, &t2);

    double time =
        (t2.tv_sec - t1.tv_sec) +
        (t2.tv_nsec - t1.tv_nsec) / 1e9;

    double err = rms_error(u, u_exact, n);

    printf("\n--- RESULTADOS ---\n");
    printf("Threads: %d\n", num_threads);
    printf("k: %d\n", k);
    printf("Grid size: %d\n", n);
    printf("Iteraciones: %d\n", max_iter);
    printf("Error RMS: %e\n", err);
    printf("Tiempo: %f segundos\n", time);

    free(x);
    free(u);
    free(f);
    free(u_exact);

    return 0;
}