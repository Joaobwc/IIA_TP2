#ifndef FUNCAO_H
#define FUNCAO_H

#include "algoritmo.h"

int calcula_fit(int a[], int *mat, int *benef, int vert);
int conta_violacoes(int a[], int *mat, int vert);
void repara_sol(int a[], int *mat, int *benef, int vert);
int evaluate(pchrom pop, struct info d, int *mat, int *benef);

#endif
