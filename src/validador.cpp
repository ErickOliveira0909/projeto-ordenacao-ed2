#include "validador.h"

#include <unordered_map>

using namespace std;

bool esta_ordenado(const vector<int>& v) {
    int n = v.size();
    for (int i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) {
            return false;
        }
    }
    return true;
}

// Verifica ordem crescente e se os elementos foram preservados (soma e XOR)
bool validar_ordenacao(const vector<int>& original, const vector<int>& ordenado) {
    if (original.size() != ordenado.size()) {
        return false;
    }

    if (!esta_ordenado(ordenado)) {
        return false;
    }

    long long soma_orig = 0;
    long long soma_ord = 0;
    unsigned long long xor_orig = 0;
    unsigned long long xor_ord = 0;

    int n = original.size();
    for (int i = 0; i < n; i++) {
        soma_orig += original[i];
        soma_ord += ordenado[i];
        xor_orig ^= (unsigned int)original[i];
        xor_ord ^= (unsigned int)ordenado[i];
    }

    return soma_orig == soma_ord && xor_orig == xor_ord;
}

// Verificacao completa por frequencia de cada elemento (usada nos testes)
bool validar_exato(const vector<int>& original, const vector<int>& ordenado) {
    if (original.size() != ordenado.size()) {
        return false;
    }

    if (!esta_ordenado(ordenado)) {
        return false;
    }

    unordered_map<int, int> freq;
    for (int x : original) {
        freq[x]++;
    }

    for (int x : ordenado) {
        if (freq[x] == 0) {
            return false;
        }
        freq[x]--;
    }

    return true;
}
