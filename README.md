# Análise Comparativa de Algoritmos de Ordenação

Projeto experimental da III Unidade de **Estrutura de Dados II** (Sistemas de Informação — UESB).

## Algoritmos Implementados (C++17)
1. **Bubble Sort** (com parada antecipada) — `src/algoritmos/bubble_sort.cpp`
2. **Selection Sort** — `src/algoritmos/selection_sort.cpp`
3. **Insertion Sort** — `src/algoritmos/insertion_sort.cpp`
4. **Shell Sort** (gaps de Knuth: `h = 3*h + 1`) — `src/algoritmos/shell_sort.cpp`
5. **Merge Sort** (contando cópias do vetor auxiliar) — `src/algoritmos/merge_sort.cpp`
6. **Quick Sort** (pivô por mediana de três + Hoare) — `src/algoritmos/quick_sort.cpp`
7. **Heap Sort** (max-heap manual) — `src/algoritmos/heap_sort.cpp`

## Estrutura
```text
├── include/           # Cabeçalhos (.h)
├── src/               # Código-fonte (.cpp), testes e experimento
│   └── algoritmos/    # Um arquivo .cpp por algoritmo
├── data/              # CSVs com dados brutos e consolidados
├── scripts/           # Script Python para gerar os gráficos
├── charts/            # Gráficos comparativos (PNG)
└── Makefile           # Compilação e execução
```

## Como Compilar e Rodar
```bash
make test       # Compila e roda os testes unitários dos 7 algoritmos
make run        # Roda o experimento completo e gera os CSVs em data/
make graficos   # Gera os gráficos em charts/ a partir do CSV consolidado
make clean      # Remove a pasta build/
```
