#!/bin/bash

# ==============================================================================
# Script de Automação de Simulações em Lote - TCC VANET Mandaguari
# Executa 30 sementes para 25, 50 e 75 veículos (Total: 90 execuções)
# ==============================================================================

# Escolha o protocolo aqui ("Baseline" ou "Geocast")
PROTOCOLO="Baseline" 

# Limpa arquivos de execuções anteriores para evitar contaminação dos CSVs
rm -f resultados_${PROTOCOLO,,}.csv rotas_percorridas_${PROTOCOLO,,}.csv

# (A linha do contador_semente.txt foi removida porque o C++ já não precisa dela)

DENSIDADES=(25 50 75)

echo "========================================================"
echo "  INICIANDO BATERIA DE SIMULAÇÕES - ${PROTOCOLO^^} (90 EXECUÇÕES)"
echo "========================================================"

for dens in "${DENSIDADES[@]}"; do
    echo ""
    echo "--------------------------------------------------------"
    echo " >>> DENSIDADE ALVO: ${dens} VEÍCULOS <<<"
    echo "--------------------------------------------------------"
    
    for i in $(seq 1 30); do
        echo "[+] Densidade ${dens}v | Semente $i de 30..."
        
        ROTA_ORIGEM="rotas_geradas/mandaguari_${dens}veh_seed${i}.rou.xml"
        ROTA_DESTINO="mandaguari.rou.xml"
        
        if [ -f "$ROTA_ORIGEM" ]; then
            cp "$ROTA_ORIGEM" "$ROTA_DESTINO"
        else
            echo "⚠️  ERRO: Arquivo $ROTA_ORIGEM não encontrado!"
            exit 1
        fi

        CONFIG_NOME="${PROTOCOLO}${dens}"
        
        # NOME DA ROTA DINÂMICO PARA O CSV: Cria uma string clara (ex: "Rota_50v_Seed_12")
        NOME_ROTA_CSV="Rota_${dens}v_Seed_${i}"

        # Executa o OMNeT++ injetando a variável --*.**.appl.nomeRota diretamente pelo terminal
        ./run -u Cmdenv -c "$CONFIG_NOME" --seed-set=$i --*.**.appl.nomeRota="\"$NOME_ROTA_CSV\"" > /dev/null 2>&1
    done
done

echo ""
echo "========================================================"
echo "  BATERIA COMPLETA CONCLUÍDA COM SUCESSO!"
echo "  Total de 90 rodadas processadas."
echo "========================================================"
