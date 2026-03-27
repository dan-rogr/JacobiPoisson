#include "poisson_opt.h"
#include <stdio.h>
#include <stdlib.h>

double exact(double x) { return x * (x - 1.0) * exp(x); }
double force(double x) { return -x * (x + 3.0) * exp(x); }

void setup_problem(int nk, double a, double h, double *f, double *u_exact) {
    for (int i = 0; i < nk; i++) {
        double xi = a + i * h;
        f[i] = force(xi);
        u_exact[i] = exact(xi);
    }
}

void apply_boundary(int nk, double *u, double *f) {
    u[0] = 0.0; u[nk - 1] = 0.0;
    f[0] = 0.0; f[nk - 1] = 0.0;
}

int jacobi_optimized(int n, double *u, double *u_new, double *f, double h, double tol) {
    int it = 0, max_iter = 10000000;
    double error = 1.0, h2 = h * h, inv_h2 = 1.0 / h2;

    while (it < max_iter && error > tol) {
        // Actualización de Jacobi en puntos internos
        for (int i = 1; i < n - 1; i++) {
            u_new[i] = 0.5 * (u[i - 1] + u[i + 1] + h2 * f[i]);
        }
        
        u_new[0] = 0.0; u_new[n - 1] = 0.0;

        // Cálculo del residuo L2 para convergencia
        double sum = 0.0;
        for (int i = 1; i < n - 1; i++) {
            double ri = (-u_new[i - 1] + 2.0 * u_new[i] - u_new[i + 1]) * inv_h2 - f[i];
            sum += ri * ri;
        }
        error = sqrt(sum / (n - 2));

        // SWAP DE PUNTEROS: u_new pasa a ser el u viejo para la siguiente iteración
        // Esto evita el uso de un bucle de copia (memcpy)
        double *temp = u;
        u = u_new;
        u_new = temp;

        it++;
    }

    if (it == max_iter) printf("Advertencia: No convergió\n");
    return it;
}

double compute_error(int nk, double *u, double *u_exact) {
    double sum = 0.0;
    for (int i = 0; i < nk; i++) {
        double diff = u[i] - u_exact[i];
        sum += diff * diff;
    }
    return sqrt(sum / nk);
}