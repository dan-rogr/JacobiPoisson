#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// ================= GLOBAL =================

int n;
double h;
double tol = 1e-6;
int max_iter = 10000000;

double *u;
double *u_old;
double *f;

double error;

// ================= FUNCIONES =================

double exact(double x) {
    return x * (x - 1.0) * exp(x);
}

double force(double x) {
    return -x * (x + 3.0) * exp(x);
}

// ================= JACOBI =================

int jacobi() {

    int it = 0;

    for (it = 0; it < max_iter; it++) {

        // copiar
        for (int i = 0; i < n; i++)
            u_old[i] = u[i];

        // jacobi
        for (int i = 1; i < n - 1; i++) {
            u[i] = 0.5 * (u_old[i - 1] + u_old[i + 1] + h * h * f[i]);
        }

        // residuo
        double sum = 0.0;

        for (int i = 1; i < n - 1; i++) {

            double r =
                (-u[i - 1] + 2 * u[i] - u[i + 1]) / (h * h) - f[i];

            sum += r * r;
        }

        error = sqrt(sum / (n - 2));

        if (error < tol)
            break;
    }

    return it;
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

    n = pow(2, k) + 1;

    double a = 0.0;
    double b = 1.0;

    h = (b - a) / (n - 1);

    double *x = malloc(n * sizeof(double));
    u = calloc(n, sizeof(double));
    u_old = malloc(n * sizeof(double));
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

    struct timespec t1, t2;

    clock_gettime(CLOCK_MONOTONIC, &t1);

    int iterations = jacobi();

    clock_gettime(CLOCK_MONOTONIC, &t2);

    double time =
        (t2.tv_sec - t1.tv_sec) +
        (t2.tv_nsec - t1.tv_nsec) / 1e9;

    double err = rms_error(u, u_exact, n);

    printf("\n--- RESULTADOS ---\n");
    printf("k: %d\n", k);
    printf("Grid size: %d\n", n);
    printf("Iteraciones: %d\n", iterations);
    printf("Error RMS: %e\n", err);
    printf("Tiempo: %f segundos\n", time);

    free(x);
    free(u);
    free(u_old);
    free(f);
    free(u_exact);

    return 0;
}