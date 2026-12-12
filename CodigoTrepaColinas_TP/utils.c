#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "utils.h"

// Leitura do ficheiro de input
// Recebe: nome do ficheiro,numero de projetos(ptr), numero de pares(ptr), beneficios(ptr)
// Devolve a matriz de incompatibilidades
int* init_dados(char *nome, int *n, int *m, int **benef)
{
	FILE *f;
	int *p, *v;
	int i,k, a, b;

	f=fopen(nome, "r");
	if(!f)
	{
		printf("Erro no acesso ao ficheiro dos dados\n");
		exit(1);
	}
	// Numero de projetos
	fscanf(f, " %d", n);
	// Numero de pares incompativeis
	fscanf(f, " %d", m);
	// Alocacao dinamica da matriz(a zeros "calloc") e do vetor de beneficios
	p = calloc((*n)*(*n), sizeof(int));
	v = malloc(sizeof(int)*(*n));
	if(!p || !v)
	{
	    printf("Erro na alocacao de memoria\n");
	    exit(1);
	}
	//Leitura dos beneficios
	for (i=0; i<*n; i++)
		fscanf(f, " %d", &v[i]);
	// Preenchimento da matriz: os indices do ficheiro começam em 1
	for(k=0; k<*m; k++)
	{
		fscanf(f, " %d %d", &a, &b);
		*(p+(a-1)*(*n)+(b-1)) = 1;
		*(p+(b-1)*(*n)+(a-1)) = 1;
	}
	fclose(f);
	*benef=v;
	return p;
}

// Gera a solucao inicial
// Parametros: solucao, numero de vertices
void gera_sol_inicial(int *sol, int v)
{
	int i, x;

	for(i=0; i<v; i++)
        sol[i]=0;
	for(i=0; i<v/2; i++)
    {
        do
			x = random_l_h(0, v-1);
        while(sol[x] != 0);
        sol[x]=1;
    }
}

// Escreve solucao
// Parametros: solucao e numero de vertices
void escreve_sol(int *sol, int vert)
{
	int i;

	printf("\nVetor: ");
	for(i=0; i<vert; i++)
		printf("%d  ", sol[i]);
	printf("\nProjetos selecionados (indice desde 1): ");
	for(i=0; i<vert; i++)
		if(sol[i]==1)
			printf("%d  ", i+1);
	printf("\n");
}

// copia vector b para a (tamanho n)
void substitui(int a[], int b[], int n)
{
    int i;
    for(i=0; i<n; i++)
        a[i]=b[i];
}

// Inicializa o gerador de numeros aleatorios com a sementes indicada
void init_rand(unsigned semente)
{
	srand(semente);
}

// Devolve valor inteiro aleatorio entre min e max
int random_l_h(int min, int max)
{
	return min + rand() % (max-min+1);
}

// Devolve um valor real aleatorio do intervalo [0, 1]
float rand_01()
{
	return ((float)rand())/RAND_MAX;
}

int flip()
{
	if((((float)rand()) / RAND_MAX) < 0.5){
		return 0;
	}
	else {
		return 1;
	}
}
