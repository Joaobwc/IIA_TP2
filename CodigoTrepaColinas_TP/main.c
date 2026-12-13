#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "algoritmo.h"
#include "utils.h"
#include "time.h"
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
        struct info EA_param;
        EA_param.popsize = 100;
        EA_param.pm = 0.0;
        EA_param.pr = 0.3;
        EA_param.tsize = 5;
        EA_param.numGenerations = 100;
        EA_param.sel_metodo = 1;
        EA_param.recomb_metodo = 1;
        EA_param.mut_metodo = 1;

        pchrom pop = NULL, parents = NULL;
        chrom best_run;
        int gen_actual, inv_pl, pior_idx, i;

        char    nome_fich[100];
        int     opcao;
        // vert: numero de projetos (N); pares: numero de pares incompativeis (M)
        int     vert, pares, num_iter=DEFAULT_ITER, k, runs, beneficio, best_beneficio=0;
        // grafo: matriz de incompatibilidades; benef: beneficio de cada projeto
        int     *grafo, *benef, *sol, *best;
        int     vizinhanca=1, aceita_iguais=0, invalidas, validas=0;
        double  soma=0, soma_quad=0, total_invalidas=0, media, desvio=0;
        //semente base, por omissão tem o valor da hora atual
        unsigned semente = (unsigned)time(NULL);



        // Parametros da Recristalizacao Simulada (valores por omissao)
        float t_max = 500, t_min = 5, farref = 0.99;
        int k_sa = 20; // iteracoes por patamar de temperatura (parametro 'k' da funcao)
        int iter_exec; // guarda as iteracoes de uma execucao
        double total_iter = 0; // acumula o total de iteracoes de todas as execucoes

        // Pesquisa local usada nos Hibridos (valores por omissao)
        int pl_metodo = 1; // 1 = Trepa-Colinas, 2 = Recristalizacao Simulada
        int pl_iter = 100; // iteracoes do Trepa-Colinas dentro dos hibridos
        int iter_pl = 0;   // iteracoes gastas na pesquisa local numa execucao
        chrom candidato;   // resultado da pesquisa local no Hibrido 2

        //Escolha com reparação ou penalização
        int reparacao = 0; // 1 com reparação, 0 com penalização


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
        // Parametros do Algoritmo Genetico (a partir do argumento 8)
        if(argc >= 9)  
                EA_param.popsize = atoi(argv[8]);
        if(argc >= 10) 
                EA_param.pm = atof(argv[9]);
        if(argc >= 11) 
                EA_param.pr = atof(argv[10]);
        if(argc >= 12) 
                EA_param.tsize = atoi(argv[11]);
        if(argc >= 13) 
                EA_param.numGenerations = atoi(argv[12]);
        if(argc >= 14) 
                EA_param.sel_metodo = atoi(argv[13]);
        if(argc >= 15) 
                EA_param.recomb_metodo = atoi(argv[14]);
        if(argc >= 16) 
                EA_param.mut_metodo = atoi(argv[15]);
        // Parametros da Recristalizacao Simulada (a partir do argumento 16)
        if(argc >= 17)
                t_max = atof(argv[16]);
        if(argc >= 18)
                t_min = atof(argv[17]);
        if(argc >= 19)
                farref = atof(argv[18]);
        if(argc >= 20)
                k_sa = atoi(argv[19]);
        // Pesquisa local dos Hibridos (argumentos 20 e 21)
        if(argc >= 21)
                pl_metodo = atoi(argv[20]);
        if(argc >= 22)
                pl_iter = atoi(argv[21]);

        EA_param.reparacao = reparacao;

        // Validacao dos parametros do AG e Hibridos (opcoes 3, 4 e 5)
        if(opcao >= 3 && (EA_param.popsize < 2 || EA_param.popsize > MAX_PROJ || EA_param.popsize % 2 != 0 ||
                          EA_param.tsize < 2 || EA_param.tsize > EA_param.popsize ||
                          EA_param.pm < 0 || EA_param.pm > 1 || EA_param.pr < 0 || EA_param.pr > 1 ||
                          EA_param.numGenerations <= 0 ||
                          (EA_param.sel_metodo != 1 && EA_param.sel_metodo != 2) ||
                          (EA_param.recomb_metodo != 1 && EA_param.recomb_metodo != 2) ||
                          (EA_param.mut_metodo != 1 && EA_param.mut_metodo != 2)))
        {
                printf("Parametros do algoritmo genetico invalidos\n");
                return 0;
        }
        // Validacao da pesquisa local dos Hibridos (opcoes 4 e 5)
        if(opcao >= 4 && ((pl_metodo != 1 && pl_metodo != 2) || pl_iter <= 0))
        {
                printf("Parametros da pesquisa local dos hibridos invalidos\n");
                return 0;
        }
        // Validacao dos parametros da Recristalizacao Simulada (opcao 2 ou hibridos que a usam)
        if((opcao == 2 || (opcao >= 4 && pl_metodo == 2)) &&
           (t_min <= 0 || t_max <= t_min || farref <= 0 || farref >= 1 || k_sa <= 0))
        {
                printf("Parametros da recristalizacao invalidos\n");
                return 0;
        }
        if(runs <= 0 || num_iter <= 0)    // substitui o if(runs <= 0)
                return 0;

        // Le a instancia: preenche a matriz de incompatibilidades e o vetor de beneficios
        grafo = init_dados(nome_fich, &vert, &pares, &benef);
        EA_param.numGenes = vert;
        if (EA_param.numGenes > MAX_PROJ)
        {
                printf("Numero de projetos excede MAX_PROJ\n");
                return 0;
        }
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

        FILE *f_csv = fopen("resultados.csv", "a");
        for(k=0; k<runs; k++)
        {
                //semente diferente a cada execução
                init_rand(semente+k);

                // --- INICIO DO BLOCO A SUBSTITUIR ---
                // Gerar solucao inicial aleatoria apenas para Pesquisa Local
                if (opcao == 1 || opcao == 2)
                {
                        gera_sol_inicial(sol, vert);
                        escreve_sol(sol, vert);
                }
                // Executa o algoritmo escolhido no menu
                switch(opcao)
                {
                        case 1:
                                beneficio = trepa_colinas(sol, grafo, vert, num_iter, benef, reparacao, vizinhanca, aceita_iguais, &invalidas);
                                total_iter += num_iter;
                                break;
                        case 2:
                                beneficio = recristalizacao_simulada(sol, grafo, vert, t_max, t_min, farref, k_sa, benef, reparacao, vizinhanca, aceita_iguais, &invalidas, &iter_exec);
                                total_iter += iter_exec;
                                break;
                        case 3: // Algoritmo Genetico
                        case 4: // Algoritmo Hibrido 1: Pesquisa local na populacao inicial
                        case 5: // Algoritmo Hibrido 2: em cada geracao, pesquisa local na melhor solucao encontrada
                                invalidas = 0;
                                iter_pl = 0;

                                pop = init_pop(EA_param);
                                invalidas += evaluate(pop, EA_param, grafo, benef);
                                total_iter += EA_param.popsize;

                                // HIBRIDO 1: refina a populacao inicial com a pesquisa local escolhida
                                if (opcao == 4)
                                {
                                        for (i = 0; i < EA_param.popsize; i++)
                                        {
                                                if (pl_metodo == 1)
                                                {
                                                        pop[i].fitness = trepa_colinas(pop[i].p, grafo, vert, pl_iter, benef, reparacao, vizinhanca, aceita_iguais, &inv_pl);
                                                        iter_exec = pl_iter;
                                                }
                                                else
                                                        pop[i].fitness = recristalizacao_simulada(pop[i].p, grafo, vert, t_max, t_min, farref, k_sa, benef, reparacao, vizinhanca, aceita_iguais, &inv_pl, &iter_exec);
                                                pop[i].valido = (conta_violacoes(pop[i].p, grafo, vert) == 0) ? 1 : 0;
                                                invalidas += inv_pl;
                                                iter_pl += iter_exec;
                                                total_iter += iter_exec;
                                        }
                                        
                                }

                                best_run = pop[0];
                                best_run = get_best(pop, EA_param, best_run);

                                parents = malloc(sizeof(chrom) * EA_param.popsize);
                                if (parents == NULL)
                                {
                                        printf("Erro na alocacao de memoria\n");
                                        exit(1);
                                }

                                gen_actual = 1;
                                while (gen_actual <= EA_param.numGenerations)
                                {
                                        if (EA_param.sel_metodo == 1)
                                                tournament_var(pop, EA_param, parents);
                                        else
                                                roleta(pop, EA_param, parents);

                                        genetic_operators(parents, EA_param, pop);
                                        invalidas += evaluate(pop, EA_param, grafo, benef);
                                        total_iter += EA_param.popsize;

                                        best_run = get_best(pop, EA_param, best_run);

                                        // HIBRIDO 2: em cada geracao, refina com a pesquisa local a melhor solucao valida encontrada
                                        // ate ao momento (nao a melhor da geracao) e coloca-a no lugar do pior individuo.
                                        // Enquanto nao houver nenhuma valida, refina o primeiro individuo da populacao inicial.
                                        if (opcao == 5)
                                        {
                                                candidato = best_run;
                                                if (pl_metodo == 1)
                                                {
                                                        candidato.fitness = trepa_colinas(candidato.p, grafo, vert, pl_iter, benef, reparacao, vizinhanca, aceita_iguais, &inv_pl);
                                                        iter_exec = pl_iter;
                                                }
                                                else
                                                        candidato.fitness = recristalizacao_simulada(candidato.p, grafo, vert, t_max, t_min, farref, k_sa, benef, reparacao, vizinhanca, aceita_iguais, &inv_pl, &iter_exec);
                                                candidato.valido = (conta_violacoes(candidato.p, grafo, vert) == 0) ? 1 : 0;
                                                iter_pl += iter_exec;
                                                total_iter += iter_exec;
                                                invalidas += inv_pl;
                                                // A Recristalizacao pode devolver uma solucao pior: so substitui se nao piorar
                                                if (best_run.valido == 0 || (candidato.valido == 1 && candidato.fitness >= best_run.fitness))
                                                        best_run = candidato;
                                                pior_idx = 0;

                                                for (i = 1; i < EA_param.popsize; i++)
                                                        if (pop[i].fitness < pop[pior_idx].fitness)
                                                                pior_idx = i;
                                                pop[pior_idx] = best_run;
                                        }
                                        gen_actual++;
                                }

                                // Passa o resultado para 'sol' e 'beneficio' para as estatisticas do main
                                substitui(sol, best_run.p, vert);
                                beneficio = best_run.fitness;

                                free(parents);
                                free(pop);
                                break;
                        default:
                                free(grafo);
                                free(benef);
                                free(sol);
                                free(best);
                                return 0;
                }

                // Escreve resultados da repeticao k (MANTEM ESTA PARTE IGUAL)
                printf("\nRepeticao %d (semente %u):", k, semente + k);
                escreve_sol(sol, vert);
                printf("Beneficio final: %d  Pares violados: %d\n", beneficio, conta_violacoes(sol, grafo, vert));
                total_invalidas += invalidas;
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

                if (opcao == 1) iter_exec = num_iter;
                else if (opcao >= 3) iter_exec = EA_param.popsize * (EA_param.numGenerations + 1) + iter_pl; // iter_pl = 0 no AG

                if (f_csv != NULL)
                        fprintf(f_csv, "%s;%d;%d;%u;%d;%d;%.2f\n",
                                nome_fich, opcao, k, semente + k, beneficio,
                                (conta_violacoes(sol, grafo, vert) == 0),
                                100.0 * invalidas / iter_exec);

        }
        // Escreve resultados globais
        // Escreve resultados globais
        printf("\n\nSolucoes finais validas: %d de %d", validas, runs);
        printf("\nVizinhos invalidos gerados: %.2f%%", 100.0 * total_invalidas / total_iter);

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
        if (f_csv != NULL)
                fclose(f_csv); // fechar o ficheiro aberto

        return 0;
}
