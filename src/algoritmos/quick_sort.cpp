#include "algoritmos.h"

using namespace std;

// Escolhe o pivo usando mediana de tres (inicio, meio e fim)
static int mediana_de_tres(vector<int>& v, int esq, int dir, Metricas& m) {
    int meio = esq + (dir - esq) / 2;

    m.comparacoes++;
    if (v[meio] < v[esq]) {
        trocar(v[esq], v[meio], m);
    }

    m.comparacoes++;
    if (v[dir] < v[esq]) {
        trocar(v[esq], v[dir], m);
    }

    m.comparacoes++;
    if (v[dir] < v[meio]) {
        trocar(v[meio], v[dir], m);
    }

    return meio;
}

// Particionamento de Hoare com pivo pela mediana de tres
static int particionar(vector<int>& v, int esq, int dir, Metricas& m) {
    int idx_pivo = mediana_de_tres(v, esq, dir, m);
    int pivo = v[idx_pivo];
    m.movimentacoes++;

    int i = esq - 1;
    int j = dir + 1;

    while (true) {
        do {
            i++;
            m.comparacoes++;
        } while (v[i] < pivo);

        do {
            j--;
            m.comparacoes++;
        } while (v[j] > pivo);

        if (i >= j) {
            return j;
        }

        trocar(v[i], v[j], m);
    }
}

// Faz recursao na menor particao para evitar estouro de pilha em vetores grandes
static void quick_sort_rec(vector<int>& v, int esq, int dir, Metricas& m) {
    while (esq < dir) {
        int p = particionar(v, esq, dir, m);

        if (p - esq < dir - (p + 1)) {
            quick_sort_rec(v, esq, p, m);
            esq = p + 1;
        } else {
            quick_sort_rec(v, p + 1, dir, m);
            dir = p;
        }
    }
}

// Quick Sort com pivo por mediana de tres e particionamento de Hoare
void quick_sort(vector<int>& v, Metricas& m) {
    int n = v.size();
    if (n < 2) {
        return;
    }

    quick_sort_rec(v, 0, n - 1, m);
}
