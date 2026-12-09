#ifndef VALIDADOR_H
#define VALIDADOR_H

#include <vector>

bool esta_ordenado(const std::vector<int>& v);
bool validar_ordenacao(const std::vector<int>& original, const std::vector<int>& ordenado);
bool validar_exato(const std::vector<int>& original, const std::vector<int>& ordenado);

#endif
