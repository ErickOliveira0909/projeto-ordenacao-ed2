#ifndef METRICAS_H
#define METRICAS_H

struct Metricas {
    long long comparacoes = 0;
    long long movimentacoes = 0;
    double tempo_ms = 0.0;

    void zerar() {
        comparacoes = 0;
        movimentacoes = 0;
        tempo_ms = 0.0;
    }
};

// Troca dois valores e conta 3 movimentacoes (tmp = a, a = b, b = tmp)
inline void trocar(int& a, int& b, Metricas& m) {
    int tmp = a;
    a = b;
    b = tmp;
    m.movimentacoes += 3;
}

#endif
