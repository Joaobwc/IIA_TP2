#ifndef GENETICO_H
#define GENETICO_H

struct info
{
    int tamanho_pop; // tamanho da população
    float pm; // probabilidade de mutação
    float pr; // probabilidade de recombinação
    int tamanho_torneio; // tamanho do torneio
    int numGeraçoes; //numero máximo de gerações
    int numGenes; // numero de genes de cada individuo
    int reparacao; // 1 para reparar inválidos, 0 para usar penalizações
    int sel_metodo; // 1 para o torneio, 2 para a roleta
    int recomb_metodo; // 1 para 1 ponto de corte, 2 para uniforme
    int mut_metodo; // 1 para binária
};

typedef struct individuo individuo, *p_individuo;

struct individuo
{
    int *p;
    int fitness;
    int valido;
};

p_individuo* init_pop(struct info d, int *mat, int *benef); // (cria e avalia a população inicial);
p_individuo get_melhor(individuo *pop, struct info d, individuo best); // (encontra o melhor indivíduo da população);
void torneio(individuo *pop, struct info d, individuo *parents); // (seleção 1: torneio);
void roleta(individuo *pop, struct info d, individuo *parents); // (seleção 2: roleta);

#endif