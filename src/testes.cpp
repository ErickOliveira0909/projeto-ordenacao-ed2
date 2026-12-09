#include "algoritmos.h"
#include "geradores.h"
#include "validador.h"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef void (*FuncaoOrdenacao)(vector<int>&, Metricas&);

struct AlgoritmoTeste {
    string nome;
    FuncaoOrdenacao funcao;
};

static bool testar_algoritmo(const AlgoritmoTeste& alg) {
    // Casos de borda
    vector<vector<int>> bordas = {
        {},
        {42},
        {2, 1},
        {1, 2},
        {5, 5, 5, 5, 5},
        {-3, 10, -1, 0, 10, -3}
    };

    for (int i = 0; i < (int)bordas.size(); i++) {
        vector<int> orig = bordas[i];
        vector<int> copia = orig;
        Metricas m;

        alg.funcao(copia, m);

        if (!validar_exato(orig, copia)) {
            cerr << "[FALHA] " << alg.nome << " falhou em caso de borda (n=" << orig.size() << ")\n";
            return false;
        }
    }

    // Os 5 cenarios com n = 100 e n = 1000
    vector<int> tamanhos = {100, 1000};
    vector<Cenario> cenarios = todos_cenarios();

    for (int c = 0; c < (int)cenarios.size(); c++) {
        for (int t = 0; t < (int)tamanhos.size(); t++) {
            int n = tamanhos[t];
            vector<int> orig = gerar_entrada(cenarios[c], n, 12345);
            vector<int> copia = orig;
            Metricas m;

            alg.funcao(copia, m);

            if (!validar_exato(orig, copia)) {
                cerr << "[FALHA] " << alg.nome << " falhou em cenario=" << nome_cenario(cenarios[c])
                     << " n=" << n << "\n";
                return false;
            }
        }
    }

    cout << "[OK] " << alg.nome << " passou em todos os testes!\n";
    return true;
}

int main() {
    vector<AlgoritmoTeste> algoritmos = {
        {"Bubble Sort", bubble_sort},
        {"Selection Sort", selection_sort},
        {"Insertion Sort", insertion_sort},
        {"Shell Sort", shell_sort},
        {"Merge Sort", merge_sort},
        {"Quick Sort", quick_sort},
        {"Heap Sort", heap_sort}
    };

    bool todos_ok = true;
    for (int i = 0; i < (int)algoritmos.size(); i++) {
        if (!testar_algoritmo(algoritmos[i])) {
            todos_ok = false;
        }
    }

    if (todos_ok) {
        return 0;
    }
    return 1;
}
