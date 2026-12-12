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
		pior = -1;    // nao existe projeto com conflito
		for(i=0; i<vert; i++)
		{
			if(a[i]==1)
			{
				// Conta os conflitos do projeto i
				c=0;
				for(j=0; j<vert; j++)
				{
					if(a[j]==1 && *(mat+i*vert+j)==1)
						c++;
				}
				// Calcula o racio do projeto i
				if(c>0)
				{
					r = (float)benef[i]/c;
					if(pior==-1 || r<pior_r || (r==pior_r && benef[i]<benef[pior]))
					{
						pior=i;
						pior_r=r;
					}
				}
			}
		}
		// Retira o pior, depois de percorrer todos os projetos
		if(pior != -1)
			a[pior]=0;
	} while(pior != -1);
}


// Avalia toda a populacao e devolve o numero de individuos invalidos gerados (antes de reparar)
int evaluate(pchrom pop, struct info d, int *mat, int *benef)
{
    int i, inv = 0;

    for (i = 0; i < d.popsize; i++)
    {
        // Conta violacoes antes da reparacao
        if (conta_violacoes(pop[i].p, mat, d.numGenes) > 0)
            inv++;

        // Repara a solucao se a opcao estiver ativa
        if (d.reparacao == 1)
            repara_sol(pop[i].p, mat, benef, d.numGenes);

        // Calcula fitness e estado de validade final
        pop[i].fitness = calcula_fit(pop[i].p, mat, benef, d.numGenes);
        pop[i].valido = (conta_violacoes(pop[i].p, mat, d.numGenes) == 0) ? 1 : 0;
    }
    return inv;
}
