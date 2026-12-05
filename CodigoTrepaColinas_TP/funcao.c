#include "funcao.h"

// Calcula a qualidade de uma solucao (com penalizacao)
// Recebe:  a solucao, a matriz de incompatibilidades, os beneficios e o numero de projetos
// Devolve: soma dos beneficios - (vi + vj) por cada par violado
int calcula_fit(int a[], int *mat, int *benef, int vert)
{
	int total=0;
	int i, j;

	for(i=0; i<vert; i++)
		//o projeto i foi escolhido
		if(a[i]==1)
		{	//Somar o benefício de i
			total+=benef[i];
			for(j=i+1; j<vert;j++)
				//j escolhido e verificação de incompativeis de i e j
				if(a[j]==1 && *(mat+i*vert+j)==1)
					total-=(benef[i]+benef[j]);

		}
	return total;
}

// Conta os pares incompativeis selecionados em simultaneo
// Recebe:  a solucao, a matriz de incompatibilidades e o numero de projetos
// Devolve: V(x); a solucao e valida se for 0
int conta_violacoes(int a[], int *mat, int vert)
{
	int num_total_violacoes=0;
	int i, j;

	for(i=0; i<vert; i++)
		//o projeto i foi escolhido
			if(a[i]==1)
			{
				for(j=i+1; j<vert;j++)
					//j escolhido e verificação de incompativeis de i e j
						if(a[j]==1 && *(mat+i*vert+j)==1)
							num_total_violacoes++;

			}
	return num_total_violacoes;
}

// Repara uma solucao invalida: retira, um de cada vez, o projeto com menor
// racio beneficio / conflitos (em empate, o de menor beneficio), ate V(x) = 0
// Recebe: a solucao (e alterada), a matriz de incompatibilidades, os beneficios e o numero de projetos
void repara_sol(int a[], int *mat, int *benef, int vert)
{
	int i, j, c, pior;
	float r, pior_r = 0;

	do
	{
		pior = -1;  //não existe projeto com conflito
		for (i=0; i <vert; i++)
		{
			if (a[i]==1)
			{	//contar conflitos do projeto i
				c=0;
				for (j=0; j<vert; j++)
				{
					if( a[j]==1 && *(mat+i*vert+j)==1)
					{
						c++;
					}
					//calcular o racio
					if (c>0)
					{
						r= (float)benef[i]/c;
						if (pior==-1 || r<pior_r || (r== pior_r && benef[i] < benef[pior]))
						{
							pior=i;
							pior_r=r;
						}
					}

				}
			}
		}
		//retirar o pior depois e percorrer todos os projetos
		if (pior !=-1)
		{
			a[pior]=0;
		}
	} while (pior !=-1);
}