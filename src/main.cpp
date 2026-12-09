#include "algoritmos.h"
#include "geradores.h"
#include "metricas.h"
#include "validador.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef void (*FuncaoOrdenacao)(vector<int>&, Metricas&);

struct AlgoritmoInfo {
    string nome;
    bool suporta_larga_escala;
    FuncaoOrdenacao funcao;
};

struct Amostra {
    double tempo_ms;
    long long comparacoes;
    long long movimentacoes;
    bool valido;
};

// ordenação simples para vetores pequenos
static void ordenar_doubles(vector<double>& v) {
    int n = v.size();
    for (int i = 1; i < n; i++) {
        double chave = v[i];
        int j = i;
        while (j > 0 && v[j - 1] > chave) {
            v[j] = v[j - 1];
            j--;
        }
        v[j] = chave;
    }
}

static void ordenar_longs(vector<long long>& v) {
    int n = v.size();
    for (int i = 1; i < n; i++) {
        long long chave = v[i];
        int j = i;
        while (j > 0 && v[j - 1] > chave) {
            v[j] = v[j - 1];
            j--;
        }
        v[j] = chave;
    }
}

static double calcular_media(const vector<double>& vals) {
    if (vals.empty()) {
        return 0.0;
    }
    double soma = 0.0;
    for (int i = 0; i < (int)vals.size(); i++) {
        soma += vals[i];
    }
    return soma / vals.size();
}

static double calcular_mediana(vector<double> vals) {
    if (vals.empty()) {
        return 0.0;
    }
    ordenar_doubles(vals);
    int n = vals.size();
    if (n % 2 == 1) {
        return vals[n / 2];
    }
    return (vals[n / 2 - 1] + vals[n / 2]) / 2.0;
}

static long long calcular_mediana_ll(vector<long long> vals) {
    if (vals.empty()) {
        return 0;
    }
    ordenar_longs(vals);
    int n = vals.size();
    if (n % 2 == 1) {
        return vals[n / 2];
    }
    return (vals[n / 2 - 1] + vals[n / 2]) / 2;
}

static double calcular_media_ll(const vector<long long>& vals) {
    if (vals.empty()) {
        return 0.0;
    }
    double soma = 0.0;
    for (int i = 0; i < (int)vals.size(); i++) {
        soma += (double)vals[i];
    }
    return soma / vals.size();
}

int main() {
    const int NUM_REPETICOES = 5;
    const int LIMITE_QUADRATICOS = 10000;

    vector<AlgoritmoInfo> algoritmos = {
        {"Bubble Sort", false, bubble_sort},
        {"Selection Sort", false, selection_sort},
        {"Insertion Sort", false, insertion_sort},
        {"Shell Sort", false, shell_sort},
        {"Merge Sort", true, merge_sort},
        {"Quick Sort", true, quick_sort},
        {"Heap Sort", true, heap_sort}
    };

    vector<int> tamanhos = {100, 1000, 5000, 10000, 50000, 100000, 500000};
    vector<Cenario> cenarios = todos_cenarios();

    ofstream arq_bruto("data/dados_brutos.csv");
    ofstream arq_cons("data/dados_consolidados.csv");

    if (!arq_bruto.is_open() || !arq_cons.is_open()) {
        cerr << "Erro: nao foi possivel abrir os arquivos CSV em data/.\n";
        return 1;
    }

    arq_bruto << "cenario,tamanho,repeticao,algoritmo,tempo_ms,comparacoes,movimentacoes,valido\n";
    arq_cons << "cenario,tamanho,algoritmo,repeticoes,tempo_mediana_ms,tempo_media_ms,"
             << "comparacoes_mediana,comparacoes_media,"
             << "movimentacoes_mediana,movimentacoes_media,todos_validos\n";

    arq_bruto << fixed << setprecision(4);
    arq_cons << fixed << setprecision(4);
    cout << fixed << setprecision(4);

    int total_execucoes = 0;
    int falhas_validacao = 0;

    cout << "=== Iniciando Experimento Comparativo de Ordenacao ===\n";

    for (int idx_cen = 0; idx_cen < (int)cenarios.size(); idx_cen++) {
        Cenario cenario = cenarios[idx_cen];
        string nome_cen = nome_cenario(cenario);

        for (int idx_tam = 0; idx_tam < (int)tamanhos.size(); idx_tam++) {
            int n = tamanhos[idx_tam];
            cout << "\n--- Cenario: " << nome_cen << " | n = " << n << " ---\n" << flush;

            // Escolhe quais algoritmos rodam para esse tamanho
            vector<int> elegiveis;
            for (int i = 0; i < (int)algoritmos.size(); i++) {
                if (n <= LIMITE_QUADRATICOS || algoritmos[i].suporta_larga_escala) {
                    elegiveis.push_back(i);
                }
            }

            vector<vector<Amostra>> amostras(elegiveis.size());

            for (int rep = 1; rep <= NUM_REPETICOES; rep++) {
                unsigned int semente = 20260000 + idx_cen * 1000000 + n + rep * 17;

                // Gera a entrada original uma unica vez para esta repeticao
                vector<int> entrada_original = gerar_entrada(cenario, n, semente);

                for (int k = 0; k < (int)elegiveis.size(); k++) {
                    AlgoritmoInfo alg = algoritmos[elegiveis[k]];

                    // Copia identica para cada algoritmo
                    vector<int> copia = entrada_original;

                    Metricas m;
                    m.zerar();

                    // Mede somente a execucao do algoritmo
                    auto inicio = chrono::steady_clock::now();
                    alg.funcao(copia, m);
                    auto fim = chrono::steady_clock::now();
                    m.tempo_ms = chrono::duration<double, milli>(fim - inicio).count();

                    bool valido = validar_ordenacao(entrada_original, copia);
                    if (!valido) {
                        falhas_validacao++;
                        cerr << "\n[ERRO DE VALIDACAO] " << alg.nome
                             << " | cenario=" << nome_cen
                             << " | n=" << n << " | rep=" << rep << "\n";
                    }

                    arq_bruto << nome_cen << ","
                              << n << ","
                              << rep << ","
                              << alg.nome << ","
                              << m.tempo_ms << ","
                              << m.comparacoes << ","
                              << m.movimentacoes << ","
                              << (valido ? "true" : "false") << "\n";

                    Amostra a;
                    a.tempo_ms = m.tempo_ms;
                    a.comparacoes = m.comparacoes;
                    a.movimentacoes = m.movimentacoes;
                    a.valido = valido;
                    amostras[k].push_back(a);

                    total_execucoes++;
                }
            }

            // Consolida as 5 repeticoes (mediana e media)
            cout << left << setw(16) << "Algoritmo"
                 << right << setw(13) << "Mediana(ms)"
                 << setw(12) << "Media(ms)"
                 << setw(15) << "Comparacoes"
                 << setw(16) << "Movimentacoes"
                 << setw(8) << "Valido" << "\n";

            for (int k = 0; k < (int)elegiveis.size(); k++) {
                AlgoritmoInfo alg = algoritmos[elegiveis[k]];
                vector<double> tempos;
                vector<long long> comps;
                vector<long long> movs;
                bool todos_ok = true;

                for (int r = 0; r < (int)amostras[k].size(); r++) {
                    tempos.push_back(amostras[k][r].tempo_ms);
                    comps.push_back(amostras[k][r].comparacoes);
                    movs.push_back(amostras[k][r].movimentacoes);
                    if (!amostras[k][r].valido) {
                        todos_ok = false;
                    }
                }

                double t_mediana = calcular_mediana(tempos);
                double t_media = calcular_media(tempos);
                long long c_mediana = calcular_mediana_ll(comps);
                double c_media = calcular_media_ll(comps);
                long long m_mediana = calcular_mediana_ll(movs);
                double m_media = calcular_media_ll(movs);

                arq_cons << nome_cen << ","
                         << n << ","
                         << alg.nome << ","
                         << NUM_REPETICOES << ","
                         << t_mediana << ","
                         << t_media << ","
                         << c_mediana << ","
                         << c_media << ","
                         << m_mediana << ","
                         << m_media << ","
                         << (todos_ok ? "true" : "false") << "\n";

                cout << left << setw(16) << alg.nome
                     << right << setw(13) << t_mediana
                     << setw(12) << t_media
                     << setw(15) << c_mediana
                     << setw(16) << m_mediana
                     << setw(8) << (todos_ok ? "OK" : "ERRO") << "\n";
            }
        }
    }

    cout << "=== Experimento finalizado ===\n";
    cout << "Total de execucoes registradas: " << total_execucoes << "\n";
    cout << "Falhas de validacao: " << falhas_validacao << "\n";
    cout << "Arquivos gerados: data/dados_brutos.csv e data/dados_consolidados.csv\n";

    if (falhas_validacao == 0) {
        return 0;
    }
    return 1;
}
