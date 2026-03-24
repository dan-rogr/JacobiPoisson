#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// ================= FUNCIONES DEL PROBLEMA =================

double exact(double x) {
    return x * (x - 1.0) * exp(x);
}

double force(double x) {
    return -x * (x + 3.0) * exp(x);
}

// ================= SETUP =================

void setup_problem(int nk, double a, double h, double *f, double *u_exact) {
    for (int i = 0; i < nk; i++) {
        double xi = a + i * h;
        f[i] = force(xi);
        u_exact[i] = exact(xi);
    }
}

void apply_boundary(int nk, double *u, double *f) {
    u[0] = 0.0;
    u[nk - 1] = 0.0;
    f[0] = 0.0;
    f[nk - 1] = 0.0;
}

// ================= JACOBI OPTIMIZADO =================

int jacobi_optimized(int n, double *u, double *u_new, double *f, double h, double tol) {

    int it = 0;
    int max_iter = 10000000;
    double error = 1.0;

    double h2 = h * h;
    double inv_h2 = 1.0 / h2;

    while (it < max_iter && error > tol) {

        // 🔹 Paso 1: actualización Jacobi
        for (int i = 1; i < n - 1; i++) {
            u_new[i] = 0.5 * (u[i - 1] + u[i + 1] + h2 * f[i]);
        }

        u_new[0] = 0.0;
        u_new[n - 1] = 0.0;

        // 🔹 Paso 2: cálculo de residuo (correcto)
        double sum = 0.0;

        for (int i = 1; i < n - 1; i++) {
            double ri = (-u_new[i - 1] + 2.0 * u_new[i] - u_new[i + 1]) * inv_h2 - f[i];
            sum += ri * ri;
        }

        error = sqrt(sum / (n - 2));

        // Swap
        double *temp = u;
        u = u_new;
        u_new = temp;

        it++;
    }

    if (it == max_iter) {
        printf("Advertencia: se alcanzo max_iter sin converger\n");
    }

    return it;
}

// ================= ERROR =================

double compute_error(int nk, double *u, double *u_exact) {

    double sum = 0.0;

    for (int i = 0; i < nk; i++) {
        double diff = u[i] - u_exact[i];
        sum += diff * diff;
    }

    return sqrt(sum / nk);
}

// ================= MAIN =================

int main(int argc, char *argv[]) {

    int k = 8;
    if (argc > 1) {
        k = atoi(argv[1]);
    }

    int nk = (1 << k) + 1;

    double a = 0.0, b = 1.0;
    double h = (b - a) / (nk - 1);

    // Memoria (doble buffer)
    double *u = (double *)calloc(nk, sizeof(double));
    double *u_new = (double *)calloc(nk, sizeof(double));
    double *f = (double *)malloc(nk * sizeof(double));
    double *u_exact = (double *)malloc(nk * sizeof(double));

    // Setup
    setup_problem(nk, a, h, f, u_exact);
    apply_boundary(nk, u, f);
    apply_boundary(nk, u_new, f);

    double tol = 1e-6;

    clock_t start = clock();

    int iterations = jacobi_optimized(nk, u, u_new, f, h, tol);

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    // 🔥 FIX CLAVE: asegurar buffer correcto
    if (iterations % 2 != 0) {
        double *temp = u;
        u = u_new;
        u_new = temp;
    }

    double rms_error = compute_error(nk, u, u_exact);

    printf("\n--- RESULTADOS (OPTIMIZADO MEMORIA) ---\n");
    printf("k: %d\n", k);
    printf("Grid size (nk): %d\n", nk);
    printf("Paso h: %e\n", h);
    printf("Iteraciones necesarias: %d\n", iterations);
    printf("Error RMS discretizacion: %e\n", rms_error);
    printf("Tiempo de ejecucion: %f segundos\n", time_spent);

    free(u);
    free(u_new);
    free(f);
    free(u_exact);

    return 0;
}