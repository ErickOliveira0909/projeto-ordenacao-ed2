#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "metricas.h"
#include <vector>

void bubble_sort(std::vector<int>& v, Metricas& m);
void selection_sort(std::vector<int>& v, Metricas& m);
void insertion_sort(std::vector<int>& v, Metricas& m);
void shell_sort(std::vector<int>& v, Metricas& m);
void merge_sort(std::vector<int>& v, Metricas& m);
void quick_sort(std::vector<int>& v, Metricas& m);
void heap_sort(std::vector<int>& v, Metricas& m);

#endif
