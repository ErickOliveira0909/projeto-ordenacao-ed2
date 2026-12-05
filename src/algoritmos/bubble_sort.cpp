#include "algoritmos.h"

using namespace std;

// Bubble Sort com parada antecipada quando nao ha trocas na passada
void bubble_sort(vector<int>& v, Metricas& m) {
    int n = v.size();
    if (n < 2) {
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        bool trocou = false;

        for (int j = 0; j < n - 1 - i; j++) {
            m.comparacoes++;
            if (v[j] > v[j + 1]) {
                trocar(v[j], v[j + 1], m);
                trocou = true;
            }
        }

        if (!trocou) {
            break;
        }
    }
}
