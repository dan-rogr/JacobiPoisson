#!/bin/bash

# Archivo CSV
OUTPUT="resultados_threads.csv"

# Encabezado
echo "threads,k,run,iterations,error,time" > $OUTPUT

# Valores de k
K_VALUES=(6 8 10 11)

# Threads
THREAD_VALUES=(2 4 8 12)

# Iteraciones por k
declare -A ITER
ITER[6]=12386
ITER[8]=198174
ITER[10]=3170536
ITER[11]=10000000

# Número de repeticiones
RUNS=10

for threads in "${THREAD_VALUES[@]}"; do

    for k in "${K_VALUES[@]}"; do

        iter=${ITER[$k]}

        echo "======================================"
        echo "Threads = $threads | k = $k"
        echo "======================================"

        total_iter=0
        total_error=0
        total_time=0

        for ((i=1; i<=RUNS; i++)); do

            # Ejecutar programa
            output=$(./threads $k $threads $iter)

            # Extraer valores
            iterations=$(echo "$output" | grep "Iteraciones" | awk '{print $(NF)}')
            error=$(echo "$output" | grep "Error RMS" | awk '{print $(NF)}')
            time=$(echo "$output" | grep "Tiempo" | awk '{print $(NF-1)}')

            # Formato decimal
            error=$(printf "%.10f" $error)
            time=$(printf "%.10f" $time)

            # Guardar CSV
            echo "$threads,$k,$i,$iterations,$error,$time" >> $OUTPUT

            # Acumular
            total_iter=$((total_iter + iterations))
            total_error=$(echo "$total_error + $error" | bc -l)
            total_time=$(echo "$total_time + $time" | bc -l)

            echo "Run $i completado"

        done

        # Promedios
        avg_iter=$((total_iter / RUNS))
        avg_error=$(echo "$total_error / $RUNS" | bc -l)
        avg_time=$(echo "$total_time / $RUNS" | bc -l)

        echo "----- PROMEDIOS -----"
        echo "Threads: $threads | k: $k"
        echo "Iteraciones promedio: $avg_iter"
        echo "Error promedio: $avg_error"
        echo "Tiempo promedio: $avg_time"
        echo ""

    done

done

echo "Resultados guardados en $OUTPUT"