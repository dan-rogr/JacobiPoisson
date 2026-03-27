#!/bin/bash

OUTPUT="resultados_fork.csv"

echo "processes,k,run,iterations,error,time" > $OUTPUT

K_VALUES=(6 8 10 11)
PROC_VALUES=(2 4 8 12)

declare -A ITER
ITER[6]=12386
ITER[8]=198174
ITER[10]=3170536
ITER[11]=10000000

RUNS=10

for proc in "${PROC_VALUES[@]}"; do

    for k in "${K_VALUES[@]}"; do

        iter=${ITER[$k]}

        echo "======================================"
        echo "Procesos = $proc | k = $k"
        echo "======================================"

        total_iter=0
        total_error=0
        total_time=0

        for ((i=1; i<=RUNS; i++)); do

            output=$(./fork $k $proc $iter)

            iterations=$(echo "$output" | grep "Iteraciones" | awk '{print $NF}')
            error=$(echo "$output" | grep "Error RMS" | awk '{print $NF}')
            time=$(echo "$output" | grep "Tiempo" | awk '{print $(NF-1)}')

            error=$(printf "%.10f" $error)
            time=$(printf "%.10f" $time)

            echo "$proc,$k,$i,$iterations,$error,$time" >> $OUTPUT

            total_iter=$((total_iter + iterations))
            total_error=$(echo "$total_error + $error" | bc -l)
            total_time=$(echo "$total_time + $time" | bc -l)

            echo "Run $i completado"

        done

        avg_iter=$((total_iter / RUNS))
        avg_error=$(echo "$total_error / $RUNS" | bc -l)
        avg_time=$(echo "$total_time / $RUNS" | bc -l)

        echo "----- PROMEDIOS -----"
        echo "Procesos: $proc | k: $k"
        echo "Iteraciones promedio: $avg_iter"
        echo "Error promedio: $avg_error"
        echo "Tiempo promedio: $avg_time"
        echo ""

    done

done

echo "Resultados guardados en $OUTPUT"