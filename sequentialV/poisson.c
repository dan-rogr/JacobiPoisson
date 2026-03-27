#include "poisson.h"
#include <stdlib.h>

double exact_sol(double x) {
    return x * (x - 1.0) * exp(x);
}

double force_term(double x) {
    return -x * (x + 3.0) * exp(x);
}

double calculate_rms_error(const double *a, const double *b, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        double d = a[i] - b[i];
        sum += d * d;
    }
    return sqrt(sum / n);
}

int solve_jacobi(Config cfg, double *u, double *u_old, const double *f) {
    int it;
    double h2 = cfg.h * cfg.h;

    for (it = 0; it < cfg.max_iter; it++) {
        // Guardar estado previo
        for (int i = 0; i < cfg.n; i++) u_old[i] = u[i];

        // Esquema de diferencias finitas
        for (int i = 1; i < cfg.n - 1; i++) {
            u[i] = 0.5 * (u_old[i - 1] + u_old[i + 1] + h2 * f[i]);
        }

        // Verificación de convergencia mediante el residuo
        double sum_sq_res = 0.0;
        for (int i = 1; i < cfg.n - 1; i++) {
            double r = (-u[i - 1] + 2.0 * u[i] - u[i + 1]) / h2 - f[i];
            sum_sq_res += r * r;
        }

        if (sqrt(sum_sq_res / (cfg.n - 2)) < cfg.tol) break;
    }
    return it;
}