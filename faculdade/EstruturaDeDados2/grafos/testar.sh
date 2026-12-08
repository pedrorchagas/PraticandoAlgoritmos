#!/bin/bash
# Compila metro.c e roda todos os testes da pasta testes/.
cd "$(dirname "$0")"
gcc -Wall -O2 -o metro metro.c || { echo "Erro de compilação."; exit 1; }

ok=0; total=0
for entrada in testes/*.in; do
    esperado="${entrada%.in}.out"
    nome=$(basename "$entrada" .in)
    total=$((total + 1))
    inicio=$(date +%s.%N)
    saida=$(timeout 5 ./metro < "$entrada" 2>&1)
    status=$?
    tempo=$(awk "BEGIN{print $(date +%s.%N) - $inicio}")
    if [ $status -eq 124 ]; then
        echo "[TEMPO ESGOTADO] $nome (mais de 5s)"
    elif [ "$saida" == "$(cat "$esperado")" ]; then
        printf "[OK]     %-20s %.2fs\n" "$nome" "$tempo"
        ok=$((ok + 1))
    else
        echo "[ERRO]   $nome"
        diff <(echo "$saida") "$esperado" | head -8 | sed 's/^/         /'
        echo "         (< sua saída   > esperado)"
    fi
done
echo "----------------------------------"
echo "$ok de $total testes passaram."
