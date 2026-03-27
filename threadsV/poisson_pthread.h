#ifndef POISSON_PTHREAD_H
#define POISSON_PTHREAD_H

#include <pthread.h>
#include <math.h>

// Estructura para pasar múltiples argumentos a cada hilo
typedef struct {
    int start;      // Índice de inicio en el arreglo
    int end;        // Índice de fin
    int n;          // Tamaño total de la malla
    int max_iter;   // Número de iteraciones a realizar
    double h;       // Paso espacial
    double *u;      // Puntero al vector solución
    double *f;      // Puntero al término fuente
} ThreadData;

// Funciones del problema
double exact_sol(double x);
double force_term(double x);
double calculate_rms_error(double *a, double *b, int n);

// Función que ejecutará cada hilo
void *jacobi_worker(void *arg);

#endif