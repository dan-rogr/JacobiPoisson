#include "poisson_fork.h"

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

void run_worker(int start, int end, int n, int max_iter, double h, double *u, double *f) {
    double h2 = h * h;
    for (int it = 0; it < max_iter; it++) {
        for (int i = start; i < end; i++) {
            // Evitamos tocar las fronteras fijas
            if (i > 0 && i < n - 1) {
                u[i] = 0.5 * (u[i - 1] + u[i + 1] + h2 * f[i]);
            }
        }
    }
}