#ifndef POISSON_H
#define POISSON_H

#include <math.h>

typedef struct {
    int n;
    double h;
    double tol;
    int max_iter;
} Config;

// Funciones de cálculo y validación
double exact_sol(double x);
double force_term(double x);
double calculate_rms_error(const double *a, const double *b, int n);

// Solver de Jacobi
int solve_jacobi(Config cfg, double *u, double *u_old, const double *f);

#endif