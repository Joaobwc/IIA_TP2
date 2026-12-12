#ifndef UTILS_H
#define UTILS_H

int* init_dados(char *nome, int *n, int *m, int **benef);
void gera_sol_inicial(int *sol, int v);
void escreve_sol(int *sol, int vert);
void substitui(int a[], int b[], int n);
void init_rand(unsigned semente);
int random_l_h(int min, int max);
float rand_01();
int flip(); // simula o lançamento de uma moeda, devolve 0 ou 1 com 50% de probabilidade

#endif
