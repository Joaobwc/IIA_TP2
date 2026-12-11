#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "algoritmo.h"
#include "utils.h"
#include <time.h>
#include <math.h>

#include "funcao.h"

#define DEFAULT_RUNS 10       // numero de execucoes por omissao
#define DEFAULT_ITER 10000    // numero de iteracoes (o ficheiro ja nao o indica)

// Mostra o menu e devolve o algoritmo escolhido (0 = sair)
int menu()
{
        int opcao, c;

        do
        {
                printf("\n===== Selecao de Projetos =====\n");
                printf("1 - Trepa-colinas first-choice\n");
                printf("2 - Recristalizacao simulada\n");
                printf("3 - Algoritmo genetico\n");
                printf("4 - Algoritmo hibrido 1\n");
                printf("5 - Algoritmo hibrido 2\n");
                printf("0 - Sair\n");
                printf("Opcao: ");
                if(scanf("%d", &opcao) != 1)
                {
                        // Entrada que nao e um numero: descarta o resto da linha
                        opcao = -1;
                        do
                                c = getchar();
                        while(c != '\n' && c != EOF);
                        if(c == EOF)
                                return 0;
                }
        } while(opcao < 0 || opcao > 5);
        return opcao;
}

int main(int argc, char *argv[])
{
        char    nome_fich[100];
        int     opcao;
        // vert: numero de projetos (N); pares: numero de pares incompativeis (M)
        int     vert, pares, num_iter=DEFAULT_ITER, k, runs, beneficio, best_beneficio=0;
        // grafo: matriz de incompatibilidades; benef: beneficio de cada projeto
        int     *grafo, *benef, *sol, *best;
        int     vizinhanca=2, aceita_iguais=1, invalidas, validas=0;
        double  soma=0, soma_quad=0, total_invalidas=0, media, desvio=0;
        //semente base, por omissão tem o valor da hora atual
        unsigned semente = (unsigned)time(NULL);

        //Escolha com reparação ou penalização
        int reparacao = 0; // 1 com reparação, 0 com penalização

        // Parametros da recristalizacao simulada (k_temp: iteracoes por temperatura)
        int     k_temp=5, iteracoes=0;
        float   t_max=100, t_min=5, farref=0.99;
        // Total de vizinhos gerados em todas as execucoes (denominador da % de invalidos)
        double  total_geradas=0;


        // Escolha do algoritmo
        opcao = menu();
        if(opcao == 0)
                return 0;
        // Ficheiro e numero de execucoes: pelos argumentos ou pedidos ao utilizador
        if(argc >= 3)
        {
                runs = atoi(argv[2]);
                strcpy(nome_fich, argv[1]);
        }
        else
                if(argc == 2)
                {
                        runs = DEFAULT_RUNS;
                        strcpy(nome_fich, argv[1]);
                }
                else
                {
                        runs = DEFAULT_RUNS;
                        printf("Nome do Ficheiro: ");
                        scanf("%99s", nome_fich);
                }
        // Semente base opcional
        if(argc >= 4)
                semente = (unsigned)atoi(argv[3]);
        if(argc >= 5)
                num_iter = atoi(argv[4]);
        if(argc >= 6)
                vizinhanca = atoi(argv[5]);
        if(argc >= 7)
                reparacao = atoi(argv[6]);
        if(argc >= 8)
                aceita_iguais = atoi(argv[7]);
        // Parametros opcionais da recristalizacao simulada
        if(argc >= 9)
                t_max = atof(argv[8]);
        if(argc >= 10)
                t_min = atof(argv[9]);
        if(argc >= 11)
                farref = atof(argv[10]);
        if(argc >= 12)
                k_temp = atoi(argv[11]);
        if(runs <= 0 || num_iter <= 0)    // substitui o if(runs <= 0)
                return 0;
        // Sem estas condicoes o ciclo da temperatura nao corre ou nao termina
        if(opcao == 2 && (t_min <= 0 || t_max <= t_min || farref <= 0 || farref >= 1 || k_temp <= 0))
        {
                printf("Parametros da recristalizacao invalidos\n");
                return 0;
        }

        // Le a instancia: preenche a matriz de incompatibilidades e o vetor de beneficios
        grafo = init_dados(nome_fich, &vert, &pares, &benef);
        // TEMPORARIO: testar a reparacao
        // int teste[3][5] = { {1,0,1,1,1}, {1,1,1,1,1}, {0,1,1,1,0} };
        // for(k=0; k<3; k++)
        // {
        //         repara_sol(teste[k], grafo, benef, vert);
        //         escreve_sol(teste[k], vert);
        //         printf("fit=%d violacoes=%d\n", calcula_fit(teste[k], grafo, benef, vert),
        //                conta_violacoes(teste[k], grafo, vert));
        // }
        // return 0;
        sol = malloc(sizeof(int)*vert);
        best = malloc(sizeof(int)*vert);
        if(sol == NULL || best == NULL)
        {
                printf("Erro na alocacao de memoria");
                exit(1);
        }
        for(k=0; k<runs; k++)
        {
                //semente diferente a cada execução
                init_rand(semente+k);
                // Gerar solucao inicial aleatoria
                gera_sol_inicial(sol, vert);
                escreve_sol(sol, vert);
                // Executa o algoritmo escolhido no menu
                switch(opcao)
                {
                        case 1:
                                // Trepa colinas
                                beneficio = trepa_colinas(sol, grafo, vert, num_iter, benef, reparacao, vizinhanca, aceita_iguais, &invalidas);
                                iteracoes = num_iter;
                                break;
                        case 2:
                                // Recristalizacao simulada
                                beneficio = recristalizacao_simulada(sol, grafo, vert, t_max, t_min, farref, k_temp, benef, reparacao, vizinhanca, aceita_iguais, &invalidas, &iteracoes);
                                break;
                        default:
                                printf("\nAlgoritmo ainda por implementar\n");
                                free(grafo);
                                free(benef);
                                free(sol);
                                free(best);
                                return 0;
                }
                // Escreve resultados da repeticao k
                printf("\nRepeticao %d (semente %u):", k, semente + k);
                escreve_sol(sol, vert);
                printf("Beneficio final: %d  Pares violados: %d\n", beneficio, conta_violacoes(sol, grafo, vert));
                total_invalidas += invalidas;
                total_geradas += iteracoes;
                // So as solucoes finais validas entram nas estatisticas
                if(conta_violacoes(sol, grafo, vert) == 0)
                {
                        soma += beneficio;
                        soma_quad += (double)beneficio * beneficio;
                        if(validas==0 || beneficio > best_beneficio)
                        {
                                best_beneficio = beneficio;
                                substitui(best, sol, vert);
                        }
                        validas++;
                }
        }
        // Escreve resultados globais
        printf("\n\nSolucoes finais validas: %d de %d", validas, runs);
        printf("\nVizinhos invalidos gerados: %.2f%%", 100.0 * total_invalidas / total_geradas);
        printf("\nIteracoes por execucao: %d", iteracoes);
        if(validas > 0)
        {
                media = soma / validas;
                // Desvio padrao amostral (como o DESVPAD do Excel)
                if(validas > 1)
                        desvio = sqrt(fmax(0, (soma_quad - validas * media * media) / (validas - 1)));
                printf("\nMedia: %.2f\nDesvio padrao: %.2f", media, desvio);
                printf("\n\nMelhor solucao encontrada");
                escreve_sol(best, vert);
                printf("Beneficio: %d\n", best_beneficio);
        }
        else
                printf("\nNenhuma solucao valida\n");

        // Liberta a memoria
        free(grafo);
        free(benef);
        free(sol);
        free(best);
        return 0;
}
