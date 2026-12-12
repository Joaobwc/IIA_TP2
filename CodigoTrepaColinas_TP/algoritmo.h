#ifndef ALGORITMO_H
#define ALGORITMO_H

#define MAX_PROJ 500 // Enunciado: N <= 500

// Estrutura para armazenar parametros do Algoritmo Genetico
struct info
{
    int   popsize;        // Tamanho da populacao
    float pm;             // Probabilidade de mutacao
    float pr;             // Probabilidade de recombinacao
    int   tsize;          // Tamanho do torneio
    int   numGenes;       // Numero de genes = numero de projetos (N)
    int   numGenerations; // Numero de geracoes
    int   reparacao;      // 1 = reparar, 0 = penalizar
    int   sel_metodo;     // 1 = torneio, 2 = roleta
    int   recomb_metodo;  // 1 = um ponto de corte, 2 = uniforme
    int   mut_metodo;     // 1 = flip de bits, 2 = troca
};

// Individuo (solucao)
typedef struct individual chrom, *pchrom;

struct individual
{
    int p[MAX_PROJ]; // Vetor binario de projetos selecionados
    int fitness;     // Qualidade da solucao
    int valido;      // 1 se V(x) == 0, 0 caso contrario
};

// --- Pesquisa Local (ja existente) ---
void gera_vizinho(int a[], int b[], int n);
void gera_vizinho2(int a[], int b[], int n);
int trepa_colinas(int sol[], int *mat, int vert, int num_iter, int *benef, int reparacao, int vizinhanca, int aceita_iguais, int *invalidas);
int recristalizacao_simulada(int sol[], int *mat, int vert, float t_max, float t_min, float farref, int k, int *benef, int reparacao, int vizinhanca, int aceita_iguais, int *invalidas, int *iteracoes);

// --- Algoritmo Genetico (adaptado da aula) ---
pchrom init_pop(struct info d);
chrom get_best(pchrom pop, struct info d, chrom best);
void write_best(chrom x, struct info d);

void tournament(pchrom pop, struct info d, pchrom parents);
void tournament_var(pchrom pop, struct info d, pchrom parents);
void roleta(pchrom pop, struct info d, pchrom parents);

void genetic_operators(pchrom parents, struct info d, pchrom offspring);
void crossover(pchrom parents, struct info d, pchrom offspring);
void crossover2(pchrom parents, struct info d, pchrom offspring);
void crossover_unif(pchrom parents, struct info d, pchrom offspring);
void mutation(pchrom offspring, struct info d);
void mutation2(pchrom offspring, struct info d);

#endif