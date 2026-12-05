#ifndef GERADORES_H
#define GERADORES_H

#include <string>
#include <vector>

enum Cenario {
    ALEATORIO,
    CRESCENTE,
    DECRESCENTE,
    QUASE_ORDENADO,
    MUITOS_REPETIDOS
};

std::string nome_cenario(Cenario cenario);
std::vector<Cenario> todos_cenarios();
std::vector<int> gerar_entrada(Cenario cenario, int n, unsigned int semente);

#endif
