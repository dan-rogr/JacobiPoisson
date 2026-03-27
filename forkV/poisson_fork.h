#ifndef POISSON_FORK_H
#define POISSON_FORK_H

#include <math.h>

// Funciones del problema
double exact_sol(double x);
double force_term(double x);
double calculate_rms_error(double *a, double *b, int n);

// Lógica del trabajador (proceso hijo)
void run_worker(int start, int end, int n, int max_iter, double h, double *u, double *f);

#endif