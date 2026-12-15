# Avaliação de Desempenho do Protocolo de Roteamento Geocast em Cenários Veiculares Urbanos Esparsos (VANETs)

Este repositório reúne os códigos-fonte, cenários de mobilidade urbana, arquivos de configuração, scripts de processamento estatístico e resultados gráficos desenvolvidos para o Trabalho de Conclusão de Curso (TCC) dedicado à análise de roteamento geográfico em Redes Veiculares *Ad-Hoc* (*Vehicular Ad-Hoc Networks* — VANETs).

O objetivo central da pesquisa é investigar o comportamento e a eficiência de entrega de mensagens em ambientes urbanos de baixa e média densidade veicular, utilizando a malha viária real do município de **Mandaguari-PR** como estudo de caso.

---

## Visão Geral do Estudo

Em cenários veiculares esparsos — característicos de cidades de pequeno e médio porte ou períodos fora do horário de pico — a conectividade direta ponta a ponta entre os veículos frequentemente não existe, gerando partições na rede. Para lidar com esse desafio, este trabalho compara experimentalmente duas abordagens distintas de disseminação de mensagens originadas a partir de uma Estação Base (BS) fixa em direção a uma região geográfica de destino (*Geocast Region*):

1. **Protocolo Principal — Geocast (*Store-Carry-Forward*):**
   Utiliza encaminhamento geográfico baseado na estratégia *Store-Carry-Forward* (armazenar, transportar e encaminhar). Quando não há vizinhos elegíveis mais próximos do destino dentro do alcance de rádio, o veículo portador retém o pacote em seu *buffer* local e o transporta fisicamente ao longo de seu deslocamento urbano até encontrar uma oportunidade de repasse, operando sem inundação indiscriminada e sem depender de confirmações de enlace.

2. **Protocolo de Referência — Baseline (*Flooding*):**
   Adota uma estratégia clássica de inundação simples. Ao receber uma mensagem da Estação Base ou de um nó vizinho, o veículo a retransmite imediatamente para todos os nós dentro de seu raio de cobertura, propagando o pacote por múltiplos saltos até atingir o destino ou expirar por tempo de vida (*TTL*).

---

## Ambiente de Simulação e Parâmetros Experimentais

Os experimentos foram conduzidos por meio de um ambiente integrado de simulação bidirecional, acoplando mobilidade veicular microscópica e comunicação sem fio de eventos discretos:

* **Mobilidade Urbana:** SUMO (*Simulation of Urban Mobility*) — versão `1.12.0`
* **Simulador de Rede:** OMNeT++ — versão `5.7`
* **Framework Veicular:** Veins (*Vehicles in Network Simulation*) — versão `5.2` (com acoplamento via interface *TraCI*)
* **Análise de Dados:** Python 3 com biblioteca `Pandas` e `Matplotlib`/`Seaborn`

### Configurações Avaliadas
* **Malha Viária:** Mapa real de Mandaguari-PR extraído do OpenStreetMap e convertido para o formato de rede do SUMO.
* **Densidades Veiculares:** 25, 50 e 75 veículos circulando simultaneamente.
* **Repetições Estatísticas:** 30 sementes aleatórias (*seeds*) independentes para cada configuração de densidade, totalizando **90 cenários de mobilidade** executados de forma pareada em ambos os protocolos.
* **Carga de Tráfego:** 25 e 50 mensagens geradas por execução ao longo de `1.800 segundos` de simulação.
* **Camada Física e Enlace:** Padrão **IEEE 802.11p** a `6 Mbps`, com potência de transmissão de `6 mW` para os veículos e `20 mW` para a Estação Base (BS).

---

## Estrutura do Repositório

A organização dos diretórios foi estruturada para separar a implementação dos protocolos, os arquivos de cenário do simulador, os scripts de pós-processamento e os gráficos resultantes:

```text
tcc-geocast-available/
├── src/                  # Implementação em C++ dos protocolos Geocast e Baseline
├── cenario_mandaguari/   # Arquivos da malha viária (SUMO) e configurações do OMNeT++/Veins
├── scripts/              # Scripts em Python para extração, limpeza e cálculo das métricas
├── graficos/             # Gráficos comparativos gerados a partir das simulações
└── README.md             # Documentação geral do repositório
