#include "geradores.h"

#include <random>

using namespace std;

string nome_cenario(Cenario cenario) {
    switch (cenario) {
        case ALEATORIO:
            return "aleatorio";
        case CRESCENTE:
            return "crescente";
        case DECRESCENTE:
            return "decrescente";
        case QUASE_ORDENADO:
            return "quase_ordenado";
        case MUITOS_REPETIDOS:
            return "muitos_repetidos";
    }
    return "desconhecido";
}

vector<Cenario> todos_cenarios() {
    return {
        ALEATORIO,
        CRESCENTE,
        DECRESCENTE,
        QUASE_ORDENADO,
        MUITOS_REPETIDOS
    };
}

vector<int> gerar_entrada(Cenario cenario, int n, unsigned int semente) {
    vector<int> v(n);
    mt19937 rng(semente);

    if (cenario == ALEATORIO) {
        int limite = n * 10;
        if (limite < 10) {
            limite = 10;
        }
        uniform_int_distribution<int> dist(0, limite);

        for (int i = 0; i < n; i++) {
            v[i] = dist(rng);
        }
    } else if (cenario == CRESCENTE) {
        for (int i = 0; i < n; i++) {
            v[i] = i;
        }
    } else if (cenario == DECRESCENTE) {
        for (int i = 0; i < n; i++) {
            v[i] = n - 1 - i;
        }
    } else if (cenario == QUASE_ORDENADO) {
        for (int i = 0; i < n; i++) {
            v[i] = i;
        }

        if (n > 1) {
            // Troca 5% das posicoes aleatoriamente (pelo menos 1 troca)
            int qtd_trocas = n / 20;
            if (qtd_trocas < 1) {
                qtd_trocas = 1;
            }
            uniform_int_distribution<int> dist(0, n - 1);

            for (int k = 0; k < qtd_trocas; k++) {
                int i = dist(rng);
                int j = dist(rng);
                int tmp = v[i];
                v[i] = v[j];
                v[j] = tmp;
            }
        }
    } else if (cenario == MUITOS_REPETIDOS) {
        // Faixa pequena de 20 valores possiveis (0 a 19)
        uniform_int_distribution<int> dist(0, 19);

        for (int i = 0; i < n; i++) {
            v[i] = dist(rng);
        }
    }

    return v;
}
