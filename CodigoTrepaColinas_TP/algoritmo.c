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

// =========================================================================
// ALGORITMO GENETICO (adaptado da aula)
// =========================================================================

// Criacao da populacao inicial (da aula)
pchrom init_pop(struct info d)
{
    int i, j;
    pchrom indiv;

    indiv = malloc(sizeof(chrom) * d.popsize);
    if (indiv == NULL)
    {
        printf("Erro na alocacao de memoria\n");
        exit(1);
    }
    for (i = 0; i < d.popsize; i++)
    {
        for (j = 0; j < d.numGenes; j++)
            indiv[i].p[j] = flip();
    }
    return indiv;
}

// Atualiza a melhor solucao encontrada (so considera individuos validos)
chrom get_best(pchrom pop, struct info d, chrom best)
{
    int i;

    for (i = 0; i < d.popsize; i++)
    {
        if (pop[i].valido == 1 && (best.valido == 0 || pop[i].fitness > best.fitness))
            best = pop[i];
    }
    return best;
}

// Escreve uma solucao na consola (adaptado da aula)
void write_best(chrom x, struct info d)
{
    int i;

    printf("\nBest individual: %d\n", x.fitness);
    for (i = 0; i < d.numGenes; i++)
        printf("%d", x.p[i]);
    putchar('\n');
}

// Torneio binario (da aula)
void tournament(pchrom pop, struct info d, pchrom parents)
{
    int i, x1, x2;

    for (i = 0; i < d.popsize; i++)
    {
        x1 = random_l_h(0, d.popsize - 1);
        do
            x2 = random_l_h(0, d.popsize - 1);
        while (x1 == x2);

        if (pop[x1].fitness > pop[x2].fitness)
            parents[i] = pop[x1];
        else
            parents[i] = pop[x2];
    }
}

// Torneio de tamanho tsize (da aula, corrigido: melhor = -1 dentro do ciclo)
void tournament_var(pchrom pop, struct info d, pchrom parents)
{
    int i, j, x, escolhidos[MAX_PROJ], melhor;

    for (i = 0; i < d.popsize; i++)
    {
        melhor = -1;
        for (j = 0; j < d.popsize; j++)
            escolhidos[j] = 0;

        for (j = 0; j < d.tsize; j++)
        {
            do
                x = random_l_h(0, d.popsize - 1);
            while (escolhidos[x] == 1);
            escolhidos[x] = 1;

            if (melhor == -1 || pop[x].fitness > pop[melhor].fitness)
                melhor = x;
        }
        parents[i] = pop[melhor];
    }
}

// Selecao por roleta (com deslocamento para lidar com fitness negativo na penalizacao)
void roleta(pchrom pop, struct info d, pchrom parents)
{
    int i, j, min_fit;
    double soma_total = 0.0, r, acum;
    double fatias[MAX_PROJ];

    min_fit = pop[0].fitness;
    for (i = 1; i < d.popsize; i++)
        if (pop[i].fitness < min_fit)
            min_fit = pop[i].fitness;

    for (i = 0; i < d.popsize; i++)
    {
        fatias[i] = (double)(pop[i].fitness - min_fit + 1);
        soma_total += fatias[i];
    }

    for (i = 0; i < d.popsize; i++)
    {
        if (soma_total <= 0.0)
        {
            parents[i] = pop[random_l_h(0, d.popsize - 1)];
        }
        else
        {
            r = rand_01() * soma_total;
            acum = 0.0;
            for (j = 0; j < d.popsize; j++)
            {
                acum += fatias[j];
                if (acum >= r || j == d.popsize - 1)
                {
                    parents[i] = pop[j];
                    break;
                }
            }
        }
    }
}

// Operadores geneticos escolhidos por parametro (da aula)
void genetic_operators(pchrom parents, struct info d, pchrom offspring)
{
    if (d.recomb_metodo == 1)
        crossover(parents, d, offspring);
    else
        crossover_unif(parents, d, offspring);

    if (d.mut_metodo == 1)
        mutation(offspring, d);
    else
        mutation2(offspring, d);
}

// Recombinacao 1 ponto de corte (da aula)
void crossover(pchrom parents, struct info d, pchrom offspring)
{
    int i, j, point;

    for (i = 0; i < d.popsize; i += 2)
    {
        if (rand_01() < d.pr)
        {
            point = random_l_h(0, d.numGenes - 1);
            for (j = 0; j < point; j++)
            {
                offspring[i].p[j] = parents[i].p[j];
                offspring[i + 1].p[j] = parents[i + 1].p[j];
            }
            for (j = point; j < d.numGenes; j++)
            {
                offspring[i].p[j] = parents[i + 1].p[j];
                offspring[i + 1].p[j] = parents[i].p[j];
            }
        }
        else
        {
            offspring[i] = parents[i];
            offspring[i + 1] = parents[i + 1];
        }
    }
}

// Recombinacao 2 pontos de corte (da aula)
void crossover2(pchrom parents, struct info d, pchrom offspring)
{
    int i, j, p1, p2, aux = 0;

    for (i = 0; i < d.popsize; i += 2)
    {
        if (rand_01() < d.pr)
        {
            p1 = random_l_h(0, d.numGenes - 1);
            do
                p2 = random_l_h(0, d.numGenes - 1);
            while (p1 == p2);

            if (p1 > p2)
            {
                aux = p1;
                p1 = p2;
                p2 = aux;
            }
            for (j = 0; j < p1; j++)
            {
                offspring[i].p[j] = parents[i].p[j];
                offspring[i + 1].p[j] = parents[i + 1].p[j];
            }
            for (j = p1; j < p2; j++)
            {
                offspring[i].p[j] = parents[i + 1].p[j];
                offspring[i + 1].p[j] = parents[i].p[j];
            }
            for (j = p2; j < d.numGenes; j++)
            {
                offspring[i].p[j] = parents[i].p[j];
                offspring[i + 1].p[j] = parents[i + 1].p[j];
            }
        }
        else
        {
            offspring[i] = parents[i];
            offspring[i + 1] = parents[i + 1];
        }
    }
}

// Recombinacao uniforme (da aula)
void crossover_unif(pchrom parents, struct info d, pchrom offspring)
{
    int i, j, mask;

    for (i = 0; i < d.popsize; i += 2)
    {
        if (rand_01() < d.pr)
        {
            for (j = 0; j < d.numGenes; j++)
            {
                mask = flip();
                if (mask == 1)
                {
                    offspring[i].p[j] = parents[i].p[j];
                    offspring[i + 1].p[j] = parents[i + 1].p[j];
                }
                else
                {
                    offspring[i].p[j] = parents[i + 1].p[j];
                    offspring[i + 1].p[j] = parents[i].p[j];
                }
            }
        }
        else
        {
            offspring[i] = parents[i];
            offspring[i + 1] = parents[i + 1];
        }
    }
}

// Mutacao binaria flip (da aula)
void mutation(pchrom offspring, struct info d)
{
    int i, j;

    for (i = 0; i < d.popsize; i++)
        for (j = 0; j < d.numGenes; j++)
            if (rand_01() < d.pm)
                offspring[i].p[j] = !(offspring[i].p[j]);
}

// Mutacao troca (da aula, protegida contra vetores so de 0s ou 1s)
void mutation2(pchrom offspring, struct info d)
{
    int i, j, p1, p2, n_sel;

    for (i = 0; i < d.popsize; i++)
    {
        if (rand_01() < d.pm)
        {
            n_sel = 0;
            for (j = 0; j < d.numGenes; j++)
                n_sel += offspring[i].p[j];

            if (n_sel == 0 || n_sel == d.numGenes)
                continue;

            do
                p1 = random_l_h(0, d.numGenes - 1);
            while (offspring[i].p[p1] != 1);

            do
                p2 = random_l_h(0, d.numGenes - 1);
            while (offspring[i].p[p2] != 0);

            offspring[i].p[p1] = 0;
            offspring[i].p[p2] = 1;
        }
    }
}