#include "algoritmos.h"

using namespace std;

// Insertion Sort: insere cada elemento na posicao correta do trecho ja ordenado
void insertion_sort(vector<int>& v, Metricas& m) {
    int n = v.size();
    if (n < 2) {
        return;
    }

    for (int i = 1; i < n; i++) {
        int chave = v[i];
        m.movimentacoes++;

        int j = i;
        while (j > 0) {
            m.comparacoes++;
            if (v[j - 1] > chave) {
                v[j] = v[j - 1];
                m.movimentacoes++;
                j--;
            } else {
                break;
            }
        }

        v[j] = chave;
        m.movimentacoes++;
    }
}
