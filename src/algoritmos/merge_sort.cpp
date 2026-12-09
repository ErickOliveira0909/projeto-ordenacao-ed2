#include "algoritmos.h"

using namespace std;

static void intercalar(vector<int>& v, vector<int>& aux, int esq, int meio, int dir, Metricas& m) {
    int i = esq;
    int j = meio + 1;
    int k = esq;

    while (i <= meio && j <= dir) {
        m.comparacoes++;
        if (v[i] <= v[j]) {
            aux[k] = v[i];
            i++;
        } else {
            aux[k] = v[j];
            j++;
        }
        k++;
        m.movimentacoes++;
    }

    while (i <= meio) {
        aux[k] = v[i];
        i++;
        k++;
        m.movimentacoes++;
    }

    while (j <= dir) {
        aux[k] = v[j];
        j++;
        k++;
        m.movimentacoes++;
    }

    // Copia de volta do vetor auxiliar para o vetor principal
    for (int p = esq; p <= dir; p++) {
        v[p] = aux[p];
        m.movimentacoes++;
    }
}

static void merge_sort_rec(vector<int>& v, vector<int>& aux, int esq, int dir, Metricas& m) {
    if (esq >= dir) {
        return;
    }

    int meio = esq + (dir - esq) / 2;
    merge_sort_rec(v, aux, esq, meio, m);
    merge_sort_rec(v, aux, meio + 1, dir, m);
    intercalar(v, aux, esq, meio, dir, m);
}

// merge Sort contabilizando as copias para e do vetor auxiliar
void merge_sort(vector<int>& v, Metricas& m) {
    int n = v.size();
    if (n < 2) {
        return;
    }

    vector<int> aux(n);
    merge_sort_rec(v, aux, 0, n - 1, m);
}
