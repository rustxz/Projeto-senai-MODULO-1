#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Declaracao_algoritmo_produtos.h"

//EXIBE DADOS DE TODOS OS PRODUTOS REGISTRADOS
void listar_produtos(int tam, const registro *p){
    printf("Lista de Produto:\n");
    for (int loop = 0; loop < tam; loop++){
        printf("Produto: %s\n", p[loop].nome);
        printf("Quantidade: %d\n", p[loop].quantidade);
        printf("Codigo: %d\n", p[loop].codigo);
        printf("Prioridade: ");
        exibir_prioridade_produto(p, loop);
        printf("\n");
    }
}

//PROCURA E EXIBE DADOS DO PRODUTO CASO ENCONTRE
void pesquisar_produto(const registro *p, int tam){
    char nome_produtos[TAM_NOME];
    int encontrado = 0;

    printf("Pesquisar produto\nDigite o nome do produto que deseja ver:\n");
    scanf(" %49[^\n]", nome_produtos);

    for (int loop = 0; loop < tam; loop++){
        if (strcmp(nome_produtos, p[loop].nome) == 0){
            printf("Produto: %s\n", p[loop].nome);
            printf("Quantidade: %d\n", p[loop].quantidade);
            printf("Codigo: %d\n", p[loop].codigo);
            printf("Prioridade: ");
            exibir_prioridade_produto(p, loop);
            encontrado = 1;
        }
    }

    if (encontrado == 0){
        printf("Produto nao encontrado.\n");
    }
}

//EXCLUI PRODUTO E CHAMADO DAS LISTAS 
int excluir_produto(registro *p, chamados *p2, int tam, int *quant){
    char nome_temp[TAM_NOME];
    printf("Digite o nome do Produto que deseja excluir:\n");
    do {
        scanf(" %49[^\n]", nome_temp);
        if (strlen(nome_temp) == 0){
            printf("Necessario preencher o espaco\n");
        }
    } while (strlen(nome_temp) == 0);

    for (int loop = 0; loop < tam; loop++){
        if (strcmp(nome_temp, p[loop].nome) == 0){
            if (p2[loop].chamado == ATENDIDO && *quant > 0){
                (*quant)--;
            }
            for (int loop2 = loop; loop2 < tam - 1; loop2++){
                p[loop2] = p[loop2 + 1];
                p2[loop2] = p2[loop2 + 1];
            }
            return 1;
        }
    }
    return 0;
}

//EXIBE DADOS DO ULTIMO CHAMADO ATENDIDO
void consultar_ultimo_atendimento(const pilha_chamados *p){
    chamados ultimo;
    if (consultar_ultimo(p, &ultimo) == 0){
        printf("Sem chamados atendidos.\n");
        return;
    }
    printf("Nome do produto: %s\n", ultimo.nome_produtos);
    printf("Prioridade: ");
    if (ultimo.prioridade == URGENTE){
        printf("URGENTE\n");
    } else if (ultimo.prioridade == PRIORITARIO){
        printf("PRIORITARIO\n");
    } else {
        printf("NORMAL\n");
    }
    printf("Status: ATENDIDO\n");
}

//EXIBE DADOS DE TODOS OS CHAMADOS CADASTRADOS
void listar_chamados(const chamados *p, int tam){
    printf("Listando todos os chamados:\n");
    for (int loop = 0; loop < tam; loop++){
        printf("Nome do produto: %s\n", p[loop].nome_produtos);
        printf("Prioridade: ");
        exibir_prioridade_chamado(p, loop);
        if (p[loop].chamado == ATENDIDO){
            printf("Status: ATENDIDO\n");
        } else {
            printf("Status: NAO ATENDIDO\n");
        }
        printf("\n");
    }
}

//COLETA O NOME DO PRODUTO E ASSOCIA A STRUCT
void cadastrar_nome(registro *p, chamados *p2, int tam, int tam2, const char *palavra){
    char nome_temp[TAM_NOME];
    int duplicado;

    printf("Insira o %s do produto:\n", palavra);
    do {
        duplicado = 0;
        do {
            scanf(" %49[^\n]", nome_temp);
            if (strlen(nome_temp) == 0){
                printf("Necessario preencher o espaco\n");
            }
        } while (strlen(nome_temp) == 0);

        for (int loop = 0; loop < tam; loop++){
            if (strcmp(nome_temp, p[loop].nome) == 0){
                printf("Nome pertencente a outro produto\n");
                duplicado = 1;
                break;
            }
        }
    } while (duplicado);

    strcpy(p2[tam2].nome_produtos, nome_temp);
    strcpy(p[tam].nome, nome_temp);
}

//COLETA O CODIGO DO PRODUTO E ASSOCIA A STRUCT
void cadastrar_codigo(registro *p, int tam, const char palavra[50]){
    printf("Insira o %s do produto:\n", palavra);
    do {
        scanf("%d", &p[tam].codigo);
        if (p[tam].codigo <= 0){
            printf("Necessario preencher o espaco\n");
        }
    } while (p[tam].codigo <= 0);
}

//COLETA A QUANTIDADE DO PRODUTO E ASSOCIA A STRUCT
void cadastrar_quantidade(registro *p, int tam, const char palavra[50]){
    printf("Insira a %s de produtos:\n", palavra);
    do {
        scanf("%d", &p[tam].quantidade);
        if (p[tam].quantidade <= 0){
            printf("Quantidade invalida. Digite um numero inteiro positivo:\n");
        }
    } while (p[tam].quantidade <= 0);
}

//COLETA A PRIORIDADE DO PRODUTO E ASSOCIA A STRUCT
void cadastrar_prioridade(registro *p, chamados *p2, int tam){
    printf("Digite 1 para Normal:\n");
    printf("Digite 2 para Prioritario:\n");
    printf("Digite 3 para Urgente:\n");
    int opcao;
    do {
        scanf("%d", &opcao);
        if (opcao > 3 || opcao < 1){
            printf("Opcao invalida\n");
        }
    } while (opcao > 3 || opcao < 1);

    switch (opcao){
        case 1:
            p[tam].Produto = NORMAL;
            break;
        case 2:
            p[tam].Produto = PRIORITARIO;
            break;
        case 3:
            p[tam].Produto = URGENTE;
            break;
    }
    p2[tam].prioridade = p[tam].Produto;
    p2[tam].chamado = NAO_ATENDIDO;
}

//MODIFICA DADOS DE PRODUTOS CASO ENCONTRE O NOME REFERENTE
void atualizar_produto(registro *p, chamados *p2, int tam){
    char nome_produtos[TAM_NOME];
    int encontrado = 0;

    printf("Pesquisar produto\nDigite o nome do produto que deseja atualizar:\n");
    scanf(" %49[^\n]", nome_produtos);

    for (int loop = 0; loop < tam; loop++){
        if (strcmp(nome_produtos, p[loop].nome) == 0){
            int opcao_troca;
            encontrado = 1;

            printf("Digite 1 para trocar nome:\n");
            printf("Digite 2 para quantidade:\n");
            printf("Digite 3 para trocar prioridade:\n");
            printf("Digite 4 para trocar codigo:\n");
            do {
                scanf("%d", &opcao_troca);
                if (opcao_troca < 1 || opcao_troca > 4){
                    printf("Opcao invalida.\n");
                }
            } while (opcao_troca < 1 || opcao_troca > 4);

            switch (opcao_troca){
                case 1: {
                    char aux[TAM_NOME];
                    strcpy(aux, p[loop].nome);
                    cadastrar_nome(p, p2, loop, loop, "novo nome");
                    printf("Troca realizada com sucesso!\n%s -> %s\n", aux, p[loop].nome);
                    break;
                }
                case 2: {
                    int aux = p[loop].quantidade;
                    cadastrar_quantidade(p, loop, "nova quantidade");
                    printf("Troca realizada com sucesso!\n%d -> %d\n", aux, p[loop].quantidade);
                    break;
                }
                case 3: {
                    if (p2[loop].chamado == ATENDIDO){
                        printf("Chamado ja atendido, impossivel alteracao\n");
                    } else {
                        status aux = p[loop].Produto;
                        cadastrar_prioridade(p, p2, loop);
                        printf("Troca realizada com sucesso!\n%d -> %d\n", aux, p[loop].Produto);
                        bubble_sort(p, p2, tam);
                    }
                    break;
                }
                case 4: {
                    int aux = p[loop].codigo;
                    cadastrar_codigo(p, loop, "novo codigo");
                    printf("Troca realizada com sucesso: %d -> %d\n", aux, p[loop].codigo);
                    break;
                }
            }
            return;
        }
    }
    if (encontrado == 0){
        printf("Produto nao encontrado.\n");
    }
}

//SETA CHAMADO NAO ATENDIDO COMO ATENDIDO E ADICIONA NA PILHA
void atender_chamado(chamados *p, int *quant, int tam, pilha_chamados *Pilha){
    char resp;

    for (int loop = 0; loop < tam; loop++){
        if (p[loop].chamado == NAO_ATENDIDO){
            if (verificar_pilha_cheia(Pilha)){
                printf("Pilha cheia durante o atendimento. Remova algum chamado para continuar.\n");
                break;
            }
            printf("Atendendo chamado:\n");
            printf("Nome do produto: %s\n", p[loop].nome_produtos);
            printf("Prioridade: ");
            exibir_prioridade_chamado(p, loop);

            if (empilhar(Pilha, p[loop]) == 0){
                printf("Nao foi possivel registrar o atendimento na pilha.\n");
                break;
            }
            p[loop].chamado = ATENDIDO;
            (*quant)++;
            printf("Status: NAO ATENDIDO -> ATENDIDO\n\n");
            printf("Deseja continuar atendendo? [S/N]\n");
            do {
                scanf(" %c", &resp);
                resp = (char)toupper((unsigned char)resp);
                if (resp != 'S' && resp != 'N'){
                    printf("Opcao invalida.\n");
                }
            } while (resp != 'S' && resp != 'N');
            if (resp == 'N'){
                break;
            }
        }
    }
}
