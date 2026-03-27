#ifndef POISSON_OPT_H
#define POISSON_OPT_H

#include <math.h>

// Configuración y funciones del problema
double exact(double x);
double force(double x);

void setup_problem(int nk, double a, double h, double *f, double *u_exact);
void apply_boundary(int nk, double *u, double *f);

// Solver y cálculo de error
int jacobi_optimized(int n, double *u, double *u_new, double *f, double h, double tol);
double compute_error(int nk, double *u, double *u_exact);

#endif