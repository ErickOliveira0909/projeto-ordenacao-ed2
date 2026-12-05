#include "algoritmos.h"

using namespace std;

// Mantem a propriedade de max-heap a partir do indice 'raiz'
static void heapify(vector<int>& v, int tam_heap, int raiz, Metricas& m) {
    int i = raiz;

    while (true) {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int maior = i;

        if (esq < tam_heap) {
            m.comparacoes++;
            if (v[esq] > v[maior]) {
                maior = esq;
            }
        }

        if (dir < tam_heap) {
            m.comparacoes++;
            if (v[dir] > v[maior]) {
                maior = dir;
            }
        }

        if (maior != i) {
            trocar(v[i], v[maior], m);
            i = maior;
        } else {
            break;
        }
    }
}

// Heap Sort com construcao e manutencao manual de max-heap
void heap_sort(vector<int>& v, Metricas& m) {
    int n = v.size();
    if (n < 2) {
        return;
    }

    // Constroi o max-heap de baixo para cima
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(v, n, i, m);
    }

    // Extrai o maior elemento (raiz) para o final do vetor
    for (int fim = n - 1; fim > 0; fim--) {
        trocar(v[0], v[fim], m);
        heapify(v, fim, 0, m);
    }
}
