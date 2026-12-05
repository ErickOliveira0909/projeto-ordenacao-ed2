#include "algoritmos.h"

using namespace std;

// Shell Sort usando sequencia de gaps de Knuth (h = 3*h + 1: 1, 4, 13, 40, 121...)
void shell_sort(vector<int>& v, Metricas& m) {
    int n = v.size();
    if (n < 2) {
        return;
    }

    int gap = 1;
    while (gap < n / 3) {
        gap = 3 * gap + 1;
    }

    while (gap >= 1) {
        for (int i = gap; i < n; i++) {
            int chave = v[i];
            m.movimentacoes++;

            int j = i;
            while (j >= gap) {
                m.comparacoes++;
                if (v[j - gap] > chave) {
                    v[j] = v[j - gap];
                    m.movimentacoes++;
                    j -= gap;
                } else {
                    break;
                }
            }

            v[j] = chave;
            m.movimentacoes++;
        }

        gap /= 3;
    }
}
