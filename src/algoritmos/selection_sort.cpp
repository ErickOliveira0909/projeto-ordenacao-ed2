#include "algoritmos.h"

using namespace std;

// selection Sort: busca o menor elemento do restante e faz no maximo 1 troca
void selection_sort(vector<int>& v, Metricas& m) {
    int n = v.size();
    if (n < 2) {
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        int idx_menor = i;

        for (int j = i + 1; j < n; j++) {
            m.comparacoes++;
            if (v[j] < v[idx_menor]) {
                idx_menor = j;
            }
        }

        if (idx_menor != i) {
            trocar(v[i], v[idx_menor], m);
        }
    }
}
