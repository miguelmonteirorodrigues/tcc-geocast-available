import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import numpy as np

sns.set_theme(style="whitegrid", font="sans-serif")
plt.rcParams.update({
    'font.size': 12,
    'axes.labelsize': 13,
    'axes.titlesize': 15,
    'figure.titlesize': 16
})

def processar_e_gerar_graficos():
    try:
        cargas = [25, 50]
        dfs_resumo = []
        dfs_rotas = []

        print("="*85)
        print("  RELATÓRIO DE SIMULAÇÃO E MÉTRICAS COMPARATIVAS (TCC)")
        print("="*85)

        for carga in cargas:
            # Baseline
            df_b_res = pd.read_csv(f'resultados_baseline_{carga}msg.csv')
            df_b_res['Protocolo'] = 'Baseline'
            df_b_res['Carga_Mensagens'] = f'{carga} Msgs'

            df_g_res = pd.read_csv(f'resultados_geocast_{carga}msg.csv')
            df_g_res['Protocolo'] = 'Geocast'
            df_g_res['Carga_Mensagens'] = f'{carga} Msgs'

            df_res_carga = pd.concat([df_b_res, df_g_res], ignore_index=True)
            df_res_carga['Cenario_Densidade'] = df_res_carga['Densidade'].astype(str) + " Veículos"

            # Correção de Overhead
            df_res_carga['Total_Transmissoes'] = np.where(
                df_res_carga['Protocolo'] == 'Baseline',
                (df_res_carga['Overhead'] * df_res_carga['Total_Recebidos']) + df_res_carga['Total_Gerados'],
                df_res_carga['Overhead'] * df_res_carga['Total_Recebidos']
            )
            df_res_carga['Overhead'] = np.where(
                df_res_carga['Total_Recebidos'] > 0,
                (df_res_carga['Total_Transmissoes'] - df_res_carga['Total_Gerados']) / df_res_carga['Total_Recebidos'],
                0.0
            )

            # Vazão (Throughput) normalizada
            df_res_carga['Throughput'] = df_res_carga['Total_Recebidos'] / (carga if carga > 0 else 1)
            dfs_resumo.append(df_res_carga)

            # Rotas
            df_b_rot = pd.read_csv(f'rotas_percorridas_baseline_{carga}msg.csv')
            df_b_rot['Protocolo'] = 'Baseline'
            df_b_rot['Carga_Mensagens'] = f'{carga} Msgs'

            df_g_rot = pd.read_csv(f'rotas_percorridas_geocast_{carga}msg.csv')
            df_g_rot['Protocolo'] = 'Geocast'
            df_g_rot['Carga_Mensagens'] = f'{carga} Msgs'

            df_rot_carga = pd.concat([df_b_rot, df_g_rot], ignore_index=True)
            df_rot_carga['Cenario_Densidade'] = df_rot_carga['Rota'].apply(
                lambda x: "25 Veículos" if "25" in str(x) else ("50 Veículos" if "50" in str(x) else "75 Veículos")
            )
            dfs_rotas.append(df_rot_carga)

        df_resumo_all = pd.concat(dfs_resumo, ignore_index=True)
        df_rotas_all = pd.concat(dfs_rotas, ignore_index=True)

        df_entregues = df_rotas_all[df_rotas_all['Evento'] == 'ENTREGUE_RSU'].copy()
        df_entregues['Atraso_Total_s'] = df_entregues['Carry_Delay_s'] + df_entregues['Tx_Delay_s']

        resumo_estatistico = df_resumo_all.groupby(['Carga_Mensagens', 'Cenario_Densidade', 'Protocolo'])[['PDR_Percent', 'Overhead', 'Throughput']].mean().reset_index()
        print(resumo_estatistico.to_string(index=False))
        print("="*85 + "\n")

        cores_protocolo = {'Baseline': '#2b5c8f', 'Geocast': '#7b2cbf'}

        for carga in [25, 50]:
            df_res_c = df_resumo_all[df_resumo_all['Carga_Mensagens'] == f'{carga} Msgs']
            df_ent_c = df_entregues[df_entregues['Carga_Mensagens'] == f'{carga} Msgs']

            # PDR (%)
            plt.figure(figsize=(11, 6))
            sns.boxplot(
                data=df_res_c, x='Cenario_Densidade', y='PDR_Percent', hue='Protocolo',
                palette=cores_protocolo, showmeans=True,
                meanprops={"marker":"o", "markerfacecolor":"white", "markeredgecolor":"black", "markersize":"6"}
            )
            plt.title(f'Taxa de Entrega de Pacotes (PDR) - {carga} Mensagens', pad=15)
            plt.xlabel('Densidade Viária')
            plt.ylabel('PDR Média (%)')
            plt.ylim(-5, 105)
            plt.legend(title='Protocolo', loc='upper left', bbox_to_anchor=(1.02, 1.0), frameon=True)
            plt.tight_layout(rect=[0, 0, 0.82, 1])
            plt.savefig(f'grafico_pdr_{carga}msg.png', dpi=300)
            plt.close()

            # OVERHEAD
            plt.figure(figsize=(11, 6))
            sns.boxplot(
                data=df_res_c, x='Cenario_Densidade', y='Overhead', hue='Protocolo',
                palette=cores_protocolo, showmeans=True,
                meanprops={"marker":"o", "markerfacecolor":"white", "markeredgecolor":"black", "markersize":"6"}
            )
            plt.title(f'Overhead de Rede - {carga} Mensagens', pad=15)
            plt.xlabel('Densidade Viária')
            plt.ylabel('Overhead (Réplicas por Entrega)')
            plt.legend(title='Protocolo', loc='upper left', bbox_to_anchor=(1.02, 1.0), frameon=True)
            plt.tight_layout(rect=[0, 0, 0.82, 1])
            plt.savefig(f'grafico_overhead_{carga}msg.png', dpi=300)
            plt.close()

            # ATRASO DE PONTA A PONTA
            if not df_ent_c.empty:
                plt.figure(figsize=(11, 6))
                sns.boxplot(
                    data=df_ent_c, x='Cenario_Densidade', y='Atraso_Total_s', hue='Protocolo',
                    palette=cores_protocolo, showmeans=True,
                    meanprops={"marker":"o", "markerfacecolor":"white", "markeredgecolor":"black", "markersize":"6"}
                )
                plt.title(f'Atraso de Ponta a Ponta (End-to-End Delay) - {carga} Mensagens', pad=15)
                plt.xlabel('Densidade Viária')
                plt.ylabel('Atraso Total (Segundos)')
                plt.legend(title='Protocolo', loc='upper left', bbox_to_anchor=(1.02, 1.0), frameon=True)
                plt.tight_layout(rect=[0, 0, 0.82, 1])
                plt.savefig(f'grafico_atraso_{carga}msg.png', dpi=300)
                plt.close()

            # NÚMERO DE SALTOS (KDE com legenda blindada e explícita)
            if not df_ent_c.empty:
                plt.figure(figsize=(11, 6))
                ax = sns.kdeplot(
                    data=df_ent_c, x='Saltos', hue='Protocolo', palette=cores_protocolo,
                    common_norm=False, fill=True, alpha=0.3, cut=0
                )
                plt.title(f'Densidade de Probabilidade de Entregas por Número de Saltos - {carga} Mensagens', pad=15)
                plt.xlabel('Número de Saltos (Hops)')
                plt.ylabel('Densidade')

                handles, labels = ax.get_legend_handles_labels()
                if labels:
                    plt.legend(handles=handles, labels=labels, title='Protocolo', loc='upper left', bbox_to_anchor=(1.02, 1.0), frameon=True)

                plt.tight_layout(rect=[0, 0, 0.82, 1])
                plt.savefig(f'grafico_sucesso_vs_saltos_{carga}msg.png', dpi=300)
                plt.close()

            # VAZÃO (THROUGHPUT)
            plt.figure(figsize=(11, 6))
            sns.boxplot(
                data=df_res_c, x='Cenario_Densidade', y='Throughput', hue='Protocolo',
                palette=cores_protocolo, showmeans=True,
                meanprops={"marker":"o", "markerfacecolor":"white", "markeredgecolor":"black", "markersize":"6"}
            )
            plt.title(f'Vazão (Throughput) Média - {carga} Mensagens', pad=15)
            plt.xlabel('Densidade Viária')
            plt.ylabel('Throughput Relativo')
            plt.legend(title='Protocolo', loc='upper left', bbox_to_anchor=(1.02, 1.0), frameon=True)
            plt.tight_layout(rect=[0, 0, 0.82, 1])
            plt.savefig(f'grafico_vazao_{carga}msg.png', dpi=300)
            plt.close()

            # DECOMPOSIÇÃO DE LATÊNCIA (TX DELAY vs CARRY DELAY)
            if not df_ent_c.empty:
                df_lat = df_ent_c.groupby(['Cenario_Densidade', 'Protocolo'])[['Carry_Delay_s', 'Tx_Delay_s']].mean().reset_index()
                df_lat['Tx_Delay_ms'] = df_lat['Tx_Delay_s'] * 1000.0

                fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))

                sns.barplot(data=df_lat, x='Cenario_Densidade', y='Carry_Delay_s', hue='Protocolo', palette=cores_protocolo, ax=ax1)
                ax1.set_title('Carry Delay (Transporte Veicular)', fontsize=13)
                ax1.set_xlabel('Densidade Viária')
                ax1.set_ylabel('Tempo Médio (Segundos)')
                ax1.legend(title='Protocolo', loc='upper left')

                sns.barplot(data=df_lat, x='Cenario_Densidade', y='Tx_Delay_ms', hue='Protocolo', palette=cores_protocolo, ax=ax2)
                ax2.set_title('Tx Delay (Transmissão Sem Fio)', fontsize=13)
                ax2.set_xlabel('Densidade Viária')
                ax2.set_ylabel('Tempo Médio (Milissegundos - ms)')
                ax2.legend(title='Protocolo', loc='upper left')

                plt.suptitle(f'Decomposição Detalhada de Atraso - {carga} Mensagens', fontsize=16)
                plt.tight_layout()
                plt.savefig(f'grafico_decomposicao_latencia_{carga}msg.png', dpi=300)
                plt.close()

            # CUSTO-BENEFÍCIO SEPARADO POR CARGA
            plt.figure(figsize=(11, 6))
            sns.scatterplot(
                data=df_res_c,
                x='Overhead', y='PDR_Percent',
                hue='Protocolo',
                style='Cenario_Densidade',
                markers=['^', 's', 'o'],
                s=120,
                palette=cores_protocolo,
                alpha=0.9
            )
            plt.title(f'Análise de Custo-Benefício (Overhead vs. PDR) - {carga} Mensagens', pad=15)
            plt.xlabel('Overhead de Rede (Réplicas por Entrega)')
            plt.ylabel('Taxa de Entrega de Pacotes - PDR (%)')
            plt.legend(title='Legenda', loc='upper left', bbox_to_anchor=(1.02, 1.0), frameon=True)
            plt.tight_layout(rect=[0, 0, 0.82, 1])
            plt.savefig(f'grafico_custo_beneficio_{carga}msg.png', dpi=300)
            plt.close()

        print("[✔] Todos os gráficos e relatórios foram gerados com sucesso!")

    except Exception as e:
        print(f"Erro na geração dos gráficos: {e}")

if __name__ == '__main__':
    processar_e_gerar_graficos()
