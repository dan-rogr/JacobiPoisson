#!/bin/bash

# Archivo CSV
OUTPUT="resultados_memory.csv"

# Encabezado
echo "k,run,iterations,error,time" > $OUTPUT

# Valores de k
K_VALUES=(6 8 10 11)

# Número de repeticiones
RUNS=10

for k in "${K_VALUES[@]}"; do

    echo "=============================="
    echo "Ejecutando para k = $k"
    echo "=============================="

    total_iter=0
    total_error=0
    total_time=0

    for ((i=1; i<=RUNS; i++)); do

        # Ejecutar programa y guardar salida
        output=$(./sequentialMemory $k)

        # Extraer valores con grep + awk
        iterations=$(echo "$output" | grep "Iteraciones necesarias" | awk '{print $(NF)}')
        error=$(echo "$output" | grep "Error RMS discretizacion" | awk '{print $(NF)}')
        time=$(echo "$output" | grep "Tiempo de ejecucion" | awk '{print $(NF-1)}')

        # Convertir a decimal compatible con bc
        error=$(printf "%.10f" $error)
        time=$(printf "%.10f" $time)

        # Guardar en CSV
        echo "$k,$i,$iterations,$error,$time" >> $OUTPUT

        # Acumular para promedio
        total_iter=$((total_iter + iterations))

        total_error=$(echo "$total_error + $error" | bc -l)
        total_time=$(echo "$total_time + $time" | bc -l)

        echo "Run $i completado"
    done

    # Promedios
    avg_iter=$((total_iter / RUNS))
    avg_error=$(echo "$total_error / $RUNS" | bc -l)
    avg_time=$(echo "$total_time / $RUNS" | bc -l)

    echo "----- PROMEDIOS para k=$k -----"
    echo "Iteraciones promedio: $avg_iter"
    echo "Error promedio: $avg_error"
    echo "Tiempo promedio: $avg_time"
    echo ""

done

echo "Resultados guardados en $OUTPUT"