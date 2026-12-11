#include <stdio.h>
#include <stdlib.h>
#include "algoritmo.h"

#include <math.h>

#include "funcao.h"
#include "utils.h"


//Vizinhança 1: inverte um bit (acrescenta ou retira um projeto)
void gera_vizinho(int a[], int b[], int n)
{
    int i, p1;

	//copiar a soluçao atual
    for(i=0; i<n; i++)
        b[i]=a[i];
	// Encontra posicao ao acaso
	p1=random_l_h(0, n-1);
	//inverter: 1-0 = 1 e 1-1 = 0
	// Encontra posicao com valor 0
    b[p1] = 1 - b[p1];

}

//Vizinhança 2: com 50% de inverter o bit, com 50% troca
void gera_vizinho2(int a[], int b[], int n)
{
	int i, p1, p2, n_sel=0;

	//copiar a solução e contar os projetos selecionados
	for(i=0; i<n; i++)
	{
		b[i]=a[i];
		n_sel+=a[i];
	}
	// Sem 0s ou sem 1s não há troca prossivel; caso contrario, metade das vezes inverte
	if (n_sel==0 || n_sel==n || rand_01() < 0.5)
	{
		gera_vizinho(a, b, n);
		return;
	}
	//encontra 0
	do
		p1=random_l_h(0, n-1);
	while(b[p1] != 0);
	// Encontra 1
	do
		p2=random_l_h(0, n-1);
	while(b[p2] != 1);

	// Troca
	b[p1] = 1;
	b[p2] = 0;

}
// Trepa colinas first-choice
// Parametros: solucao, matriz de adjacencias, numero de vertices e numero de iteracoes
// Devolve o custo da melhor solucao encontrada
int trepa_colinas(int sol[], int *mat, int vert, int num_iter, int *benef, int reparacao, int vizinhanca, int aceita_iguais, int *invalidas)
{
	int *nova_sol, custo, custo_viz, i;

	nova_sol = malloc(sizeof(int)*vert);
	if(nova_sol == NULL)
	{
		printf("Erro na alocacao de memoria");
		exit(1);
	}
	*invalidas = 0;
	if(reparacao)
		repara_sol(sol, mat, benef, vert);
	custo = calcula_fit(sol, mat, benef, vert);
	for(i=0; i<num_iter; i++)
	{
		if(vizinhanca == 1)
			gera_vizinho(sol, nova_sol, vert);
		else
			gera_vizinho2(sol, nova_sol, vert);
		// Conta os vizinhos invalidos gerados (antes de reparar)
		if(conta_violacoes(nova_sol, mat, vert) > 0)
			(*invalidas)++;
		if(reparacao)
			repara_sol(nova_sol, mat, benef, vert);
		custo_viz = calcula_fit(nova_sol, mat, benef, vert);
		// Aceita se melhorar, ou se for igual e a opcao estiver ativa
		if(custo_viz > custo || (aceita_iguais && custo_viz == custo))
		{
			substitui(sol, nova_sol, vert);
			custo = custo_viz;
		}
	}
	free(nova_sol);
	return custo;
}

// Recristalizacao simulada
int recristalizacao_simulada(int sol[], int *mat, int vert, float t_max, float t_min, float farref, int k, int *benef, int reparacao, int vizinhanca, int aceita_iguais, int *invalidas, int *iteracoes)
{
	int *nova_sol, custo, custo_viz, i;
	float t;

	nova_sol = malloc(sizeof(int)*vert);
	if(nova_sol == NULL)
	{
		printf("Erro na alocacao de memoria");
		exit(1);
	}

	// Inicializa os contadores a 0
	*invalidas = 0;
	*iteracoes = 0;

	if(reparacao) // verifica se a reparação foi ativada
		repara_sol(sol, mat, benef, vert);

	t = t_max;

	while(t > t_min) // a cada iteração, o t fica cada vez mais baixo
	{
		custo = calcula_fit(sol, mat, benef, vert);
		for(i = 0; i < k; i++)
		{
			if(vizinhanca == 1) // se a vizinhança for 1, vai criar o vizinho1
				gera_vizinho(sol, nova_sol, vert);

			else // se for != 1, vai criar o vizinho2
				gera_vizinho2(sol, nova_sol, vert);

			if(conta_violacoes(nova_sol, mat, vert) > 0) // vai contar quantas vilações (incompatibilidades) existem
				(*invalidas)++;

			if(reparacao)
				repara_sol(nova_sol, mat, benef, vert);

			custo_viz = calcula_fit(nova_sol, mat, benef, vert);


			// aceita se o custo_viz > custo ou se aceita_iguais = 1 && custo_viz == custo
			if(custo_viz > custo || (aceita_iguais && custo_viz == custo)) 
			{
				substitui(sol, nova_sol, vert);
				custo = custo_viz;
			}

			else // senão, o vizinho pior vai a "sorteio" para ver se entra ou não
			{
				if(custo_viz < custo && rand_01() <= exp((custo_viz - custo) / t))
				{
					substitui(sol, nova_sol, vert);
					custo = custo_viz;
				}
			}
			(*iteracoes)++;
		}
		t = t * farref;
	}
	custo = calcula_fit(sol, mat, benef, vert);

	free(nova_sol);
	return custo;
}
