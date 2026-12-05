#!/usr/bin/env bash

# Uso: ./benchmark.sh <num_execuções>
# Se o <num_execuções> não for informado 
# ou não for um número, usa 100 como fallback
# Os resultados serão gravados em resultados_benchmark.txt

set -e
destino="resultados_benchmark.txt"
benchmarks="$1"

if [[ -z "$benchmarks" ]] ; then
    benchmarks=100
fi

if ! [[ $benchmarks =~ ^[0-9]+$ ]]; then
    echo "[ERRO] $benchmarks não é um número inteiro" >&2
    exit 1
fi

printf '' > "$destino" # limpa o arquivo
echo "Executando os $benchmarks benchmarks..."
for ((i = 1; i <= benchmarks; i++)); do
    echo -e "EXECUÇÃO $i" >> "$destino"
    ./cityroute --benchmark >> "$destino"
    printf '\n' >> "$destino"
done