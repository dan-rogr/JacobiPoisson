#include "poisson_pthread.h"

double exact_sol(double x) { return x * (x - 1.0) * exp(x); }
double force_term(double x) { return -x * (x + 3.0) * exp(x); }

double calculate_rms_error(double *a, double *b, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        double d = a[i] - b[i];
        sum += d * d;
    }
    return sqrt(sum / n);
}

/**
 * Cada hilo ejecuta esta función sobre un "pedazo" (chunk) de la malla.
 * Nota: Al no haber barreras de sincronización entre iteraciones,
 * esto se considera un método de Jacobi Asíncrono.
 */
void *jacobi_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    double h2 = data->h * data->h;

    for (int it = 0; it < data->max_iter; it++) {
        for (int i = data->start; i < data->end; i++) {
            // Solo actualizamos puntos internos (no fronteras)
            if (i > 0 && i < data->n - 1) {
                data->u[i] = 0.5 * (data->u[i - 1] + data->u[i + 1] + h2 * data->f[i]);
            }
        }
    }
    return NULL;
}