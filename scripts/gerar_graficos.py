#!/usr/bin/env python3
"""
Gera graficos comparativos (300 DPI) em charts/ e tabelas resumo em data/tabelas_resumo.md
a partir de data/dados_consolidados.csv.
"""

import os
os.environ.setdefault("MPLCONFIGDIR", "/tmp/matplotlib")

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

DATA_PATH = "data/dados_consolidados.csv"
CHART_DIR = "charts"
TABELAS_PATH = "data/tabelas_resumo.md"

ALGORITMOS_ORDEM = [
    "Bubble Sort",
    "Selection Sort",
    "Insertion Sort",
    "Shell Sort",
    "Merge Sort",
    "Quick Sort",
    "Heap Sort",
]

ALGORITMOS_GRANDES = ["Merge Sort", "Quick Sort", "Heap Sort"]

CORES = {
    "Bubble Sort":    "#d62728",
    "Selection Sort": "#ff7f0e",
    "Insertion Sort": "#9467bd",
    "Shell Sort":     "#8c564b",
    "Merge Sort":     "#1f77b4",
    "Quick Sort":     "#2ca02c",
    "Heap Sort":      "#17becf",
}

MARCADORES = {
    "Bubble Sort":    "o",
    "Selection Sort": "s",
    "Insertion Sort": "^",
    "Shell Sort":     "D",
    "Merge Sort":     "v",
    "Quick Sort":     "P",
    "Heap Sort":      "X",
}

CENARIOS_LABELS = {
    "aleatorio":        "Aleatório",
    "crescente":        "Crescente",
    "decrescente":      "Decrescente",
    "quase_ordenado":   "Quase Ordenado",
    "muitos_repetidos": "Muitos Repetidos",
}

plt.rcParams.update({
    "font.size": 10,
    "axes.titlesize": 11.5,
    "axes.titleweight": "bold",
    "axes.grid": True,
    "grid.alpha": 0.3,
    "legend.frameon": True,
    "legend.framealpha": 0.92,
})


def fig1_tempo_vs_tamanho(df: pd.DataFrame) -> None:
    sub = df[(df["cenario"] == "aleatorio") & (df["tamanho"] <= 10000)]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5.2))

    for alg in ALGORITMOS_ORDEM:
        d = sub[sub["algoritmo"] == alg].sort_values("tamanho")
        ax1.plot(d["tamanho"], d["tempo_mediana_ms"], marker=MARCADORES[alg],
                 color=CORES[alg], linewidth=2, label=alg)
        ax2.plot(d["tamanho"], d["tempo_mediana_ms"], marker=MARCADORES[alg],
                 color=CORES[alg], linewidth=2, label=alg)

    ax1.set_title("Escala Linear (evidencia crescimento O(n²))")
    ax1.set_xlabel("Tamanho da entrada (n)")
    ax1.set_ylabel("Tempo mediano de execução (ms)")
    ax1.set_xticks([100, 1000, 5000, 10000])

    ax2.set_title("Escala Logarítmica (detalha algoritmos eficientes)")
    ax2.set_xlabel("Tamanho da entrada (n)")
    ax2.set_ylabel("Tempo mediano de execução (ms) [log]")
    ax2.set_yscale("log")
    ax2.set_xticks([100, 1000, 5000, 10000])
    ax2.legend(loc="lower right", fontsize=9)

    fig.suptitle("Figura 1 – Tamanho da entrada × Tempo de execução (Cenário Aleatório)",
                 fontsize=13, fontweight="bold", y=0.99)
    fig.tight_layout(rect=[0, 0, 1, 0.95])
    fig.savefig(os.path.join(CHART_DIR, "fig1_tempo_vs_tamanho.png"), dpi=300)
    plt.close(fig)


def fig2_comparacoes_vs_tamanho(df: pd.DataFrame) -> None:
    sub = df[(df["cenario"] == "aleatorio") & (df["tamanho"] <= 10000)]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5.2))

    for alg in ALGORITMOS_ORDEM:
        d = sub[sub["algoritmo"] == alg].sort_values("tamanho")
        ax1.plot(d["tamanho"], d["comparacoes_mediana"] / 1e6, marker=MARCADORES[alg],
                 color=CORES[alg], linewidth=2, label=alg)
        ax2.plot(d["tamanho"], d["comparacoes_mediana"], marker=MARCADORES[alg],
                 color=CORES[alg], linewidth=2, label=alg)

    ax1.set_title("Escala Linear (em milhões de comparações)")
    ax1.set_xlabel("Tamanho da entrada (n)")
    ax1.set_ylabel("Comparações medianas (× 10⁶)")
    ax1.set_xticks([100, 1000, 5000, 10000])

    ax2.set_title("Escala Logarítmica (comparação entre todas as classes)")
    ax2.set_xlabel("Tamanho da entrada (n)")
    ax2.set_ylabel("Número mediano de comparações [log]")
    ax2.set_yscale("log")
    ax2.set_xticks([100, 1000, 5000, 10000])
    ax2.legend(loc="lower right", fontsize=9)

    fig.suptitle("Figura 2 – Tamanho da entrada × Número de comparações (Cenário Aleatório)",
                 fontsize=13, fontweight="bold", y=0.99)
    fig.tight_layout(rect=[0, 0, 1, 0.95])
    fig.savefig(os.path.join(CHART_DIR, "fig2_comparacoes_vs_tamanho.png"), dpi=300)
    plt.close(fig)


def fig3_comparacao_cenarios(df: pd.DataFrame) -> None:
    sub = df[df["tamanho"] == 10000]
    cenarios = list(CENARIOS_LABELS.keys())
    x = np.arange(len(cenarios))
    largura = 0.11

    fig, ax = plt.subplots(figsize=(13, 5.6))

    for idx, alg in enumerate(ALGORITMOS_ORDEM):
        valores = []
        for cen in cenarios:
            val = sub[(sub["cenario"] == cen) & (sub["algoritmo"] == alg)]["tempo_mediana_ms"].values[0]
            valores.append(val)
        desloc = (idx - (len(ALGORITMOS_ORDEM) - 1) / 2.0) * largura
        ax.bar(x + desloc, valores, width=largura, color=CORES[alg], label=alg, edgecolor="black", linewidth=0.4)

    ax.set_yscale("log")
    ax.set_xticks(x)
    ax.set_xticklabels([CENARIOS_LABELS[c] for c in cenarios], fontsize=10.5)
    ax.set_xlabel("Cenário de entrada")
    ax.set_ylabel("Tempo mediano de execução (ms) [escala log]")
    ax.set_title("Figura 3 – Comparação dos 7 algoritmos nos 5 cenários de entrada (n = 10.000)",
                 fontsize=12.5, fontweight="bold")
    ax.legend(ncol=4, loc="upper center", bbox_to_anchor=(0.5, -0.14), fontsize=9.5)

    fig.tight_layout()
    fig.savefig(os.path.join(CHART_DIR, "fig3_comparacao_cenarios.png"), dpi=300, bbox_inches="tight")
    plt.close(fig)


def fig4_larga_escala(df: pd.DataFrame) -> None:
    sub = df[(df["tamanho"] >= 50000) & (df["algoritmo"].isin(ALGORITMOS_GRANDES))]
    cenarios_foco = ["aleatorio", "crescente", "decrescente", "muitos_repetidos"]

    fig, axes = plt.subplots(2, 2, figsize=(12.5, 8.2), sharex=True)
    axes = axes.flatten()

    for ax, cen in zip(axes, cenarios_foco):
        for alg in ALGORITMOS_GRANDES:
            d = sub[(sub["cenario"] == cen) & (sub["algoritmo"] == alg)].sort_values("tamanho")
            ax.plot(d["tamanho"] / 1000.0, d["tempo_mediana_ms"], marker=MARCADORES[alg],
                    color=CORES[alg], linewidth=2.2, label=alg)
        ax.set_title(f"Cenário: {CENARIOS_LABELS[cen]}")
        ax.set_xlabel("Tamanho da entrada (× 1.000 elementos)")
        ax.set_ylabel("Tempo mediano (ms)")
        ax.set_xticks([50, 100, 500])
        ax.legend(loc="upper left", fontsize=9)

    fig.suptitle("Figura 4 – Desempenho em larga escala: Merge, Quick e Heap Sort (n = 50k a 500k)",
                 fontsize=13, fontweight="bold", y=0.99)
    fig.tight_layout(rect=[0, 0, 1, 0.96])
    fig.savefig(os.path.join(CHART_DIR, "fig4_larga_escala.png"), dpi=300)
    plt.close(fig)


def fig5_movimentacoes(df: pd.DataFrame) -> None:
    sub = df[(df["cenario"] == "aleatorio") & (df["tamanho"] == 10000)].copy()
    sub["ordem"] = sub["algoritmo"].apply(lambda a: ALGORITMOS_ORDEM.index(a))
    sub = sub.sort_values("ordem")

    fig, ax = plt.subplots(figsize=(10.5, 5.0))
    barras = ax.bar(sub["algoritmo"], sub["movimentacoes_mediana"],
                    color=[CORES[a] for a in sub["algoritmo"]], edgecolor="black", linewidth=0.5)
    ax.set_yscale("log")
    ax.set_xlabel("Algoritmo de ordenação")
    ax.set_ylabel("Número mediano de movimentações [escala log]")
    ax.set_title("Figura 5 – Quantidade de movimentações/atribuições (Cenário Aleatório, n = 10.000)",
                 fontsize=12, fontweight="bold")
    ax.tick_params(axis="x", rotation=15)

    for barra in barras:
        h = barra.get_height()
        ax.annotate(f"{int(h):,}".replace(",", "."),
                    xy=(barra.get_x() + barra.get_width() / 2, h),
                    xytext=(0, 4), textcoords="offset points",
                    ha="center", va="bottom", fontsize=8.5, fontweight="bold")

    ax.set_ylim(top=sub["movimentacoes_mediana"].max() * 3.0)
    fig.tight_layout()
    fig.savefig(os.path.join(CHART_DIR, "fig5_movimentacoes.png"), dpi=300)
    plt.close(fig)


def gerar_tabelas_markdown(df: pd.DataFrame) -> None:
    linhas = ["# Tabelas Consolidadas dos Experimentos (Mediana de 5 Repetições)\n"]

    # 1. Tempo mediano (ms) - Aleatorio (todos os tamanhos)
    linhas.append("## 1. Tempo Mediano de Execução (ms) — Cenário Aleatório\n")
    linhas.append("| n | " + " | ".join(ALGORITMOS_ORDEM) + " |")
    linhas.append("| ---: | " + " | ".join(["---:"] * len(ALGORITMOS_ORDEM)) + " |")
    for n in [100, 1000, 5000, 10000, 50000, 100000, 500000]:
        vals = []
        for alg in ALGORITMOS_ORDEM:
            m = df[(df["cenario"] == "aleatorio") & (df["tamanho"] == n) & (df["algoritmo"] == alg)]
            vals.append(f"{m['tempo_mediana_ms'].values[0]:.4f}" if len(m) else "—")
        linhas.append(f"| {n:,}".replace(",", ".") + " | " + " | ".join(vals) + " |")

    # 2. Tempo mediano (ms) - Todos os cenarios para n = 10.000
    linhas.append("\n## 2. Tempo Mediano de Execução (ms) por Cenário — n = 10.000\n")
    linhas.append("| Cenário | " + " | ".join(ALGORITMOS_ORDEM) + " |")
    linhas.append("| :--- | " + " | ".join(["---:"] * len(ALGORITMOS_ORDEM)) + " |")
    for cen, label in CENARIOS_LABELS.items():
        vals = []
        for alg in ALGORITMOS_ORDEM:
            m = df[(df["cenario"] == cen) & (df["tamanho"] == 10000) & (df["algoritmo"] == alg)]
            vals.append(f"{m['tempo_mediana_ms'].values[0]:.4f}")
        linhas.append(f"| {label} | " + " | ".join(vals) + " |")

    # 3. Comparacoes medianas - Aleatorio (n = 100 a 10.000)
    linhas.append("\n## 3. Comparações Medianas — Cenário Aleatório\n")
    linhas.append("| n | " + " | ".join(ALGORITMOS_ORDEM) + " |")
    linhas.append("| ---: | " + " | ".join(["---:"] * len(ALGORITMOS_ORDEM)) + " |")
    for n in [100, 1000, 5000, 10000, 50000, 100000, 500000]:
        vals = []
        for alg in ALGORITMOS_ORDEM:
            m = df[(df["cenario"] == "aleatorio") & (df["tamanho"] == n) & (df["algoritmo"] == alg)]
            vals.append(f"{int(m['comparacoes_mediana'].values[0]):,}".replace(",", ".") if len(m) else "—")
        linhas.append(f"| {n:,}".replace(",", ".") + " | " + " | ".join(vals) + " |")

    # 4. Movimentacoes medianas - Aleatorio
    linhas.append("\n## 4. Movimentações Medianas — Cenário Aleatório\n")
    linhas.append("| n | " + " | ".join(ALGORITMOS_ORDEM) + " |")
    linhas.append("| ---: | " + " | ".join(["---:"] * len(ALGORITMOS_ORDEM)) + " |")
    for n in [100, 1000, 5000, 10000, 50000, 100000, 500000]:
        vals = []
        for alg in ALGORITMOS_ORDEM:
            m = df[(df["cenario"] == "aleatorio") & (df["tamanho"] == n) & (df["algoritmo"] == alg)]
            vals.append(f"{int(m['movimentacoes_mediana'].values[0]):,}".replace(",", ".") if len(m) else "—")
        linhas.append(f"| {n:,}".replace(",", ".") + " | " + " | ".join(vals) + " |")

    # 5. Larga escala n = 500.000 nos 5 cenarios
    linhas.append("\n## 5. Larga Escala (n = 500.000) — Tempo Mediano (ms) nos 5 Cenários\n")
    linhas.append("| Cenário | Merge Sort | Quick Sort | Heap Sort |")
    linhas.append("| :--- | ---: | ---: | ---: |")
    for cen, label in CENARIOS_LABELS.items():
        vals = []
        for alg in ALGORITMOS_GRANDES:
            m = df[(df["cenario"] == cen) & (df["tamanho"] == 500000) & (df["algoritmo"] == alg)]
            vals.append(f"{m['tempo_mediana_ms'].values[0]:.4f}")
        linhas.append(f"| {label} | " + " | ".join(vals) + " |")

    with open(TABELAS_PATH, "w", encoding="utf-8") as f:
        f.write("\n".join(linhas) + "\n")


def main() -> None:
    os.makedirs(CHART_DIR, exist_ok=True)
    df = pd.read_csv(DATA_PATH)

    fig1_tempo_vs_tamanho(df)
    fig2_comparacoes_vs_tamanho(df)
    fig3_comparacao_cenarios(df)
    fig4_larga_escala(df)
    fig5_movimentacoes(df)
    gerar_tabelas_markdown(df)

    print("Graficos gerados em charts/:")
    for arq in sorted(os.listdir(CHART_DIR)):
        print("  -", os.path.join(CHART_DIR, arq))
    print(f"Tabelas resumo geradas em: {TABELAS_PATH}")


if __name__ == "__main__":
    main()
