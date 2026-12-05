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
//
// int recristalizacao_simulada(int sol[], int *mat, int vert)
// {
// 	int *nova_sol, custo, custo_viz, i,k;
//
// 	float t_max, t_min, farref, t, itera =0;
// 	k=5;
// 	t_max=100;
// 	t_min = 5;
// 	farref = 0.99;
//
// 	nova_sol = malloc(sizeof(int)*vert);
// 	if(nova_sol == NULL)
// 	{
// 		printf("Erro na alocacao de memoria");
// 		exit(1);
// 	}
// 	t=t_max;
// 	while (t>t_min)
// 	{
// 		custo = calcula_fit(sol, mat, vert);
// 		for(i=0; i<k; i++)
// 		{
// 			// Gera vizinho1 - teste da primeira vizinhaça
// 			gera_vizinho(sol, nova_sol, vert);
//
// 			//Gera vizinho2 - teste da segunga vizinhaça
// 			//gera_vizinho2(sol, nova_sol, vert);
//
// 			// Avalia vizinho
// 			custo_viz = calcula_fit(nova_sol, mat, vert);
// 			// Aceita vizinho se o custo diminuir (problema de minimizacao)
// 			//if(custo_viz < custo)
// 			if(custo_viz <= custo) //o igual permite o algoritmo evitar planaltos
// 			{
// 				substitui(sol, nova_sol, vert);
// 				custo = custo_viz;
// 			}
// 			//Se a solução for pior aceitamos a solução pior, na expectativa
// 			else
// 			{
// 				if (rand_01()<= exp((custo-custo_viz)/t))//tem que ser uma probabilidade baixa para não aceitar muitas vezes e não tornar o algoritmo trepa colina completamente aleatorio na procura da solução ótima
// 				{
// 					substitui(sol, nova_sol, vert);
// 					custo = custo_viz;
//
// 				}
// 			}
// 			itera++;
// 		}
// 		t = t* farref;
// 	}
// 	printf("Iterações: %f", itera);
// 	// Avalia solucao inicial
// 	custo = calcula_fit(sol, mat, vert);
//
// 	free(nova_sol);
// 	return custo;
// }
