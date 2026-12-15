#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Declaracao_algoritmo_produtos.h"

//LISTA TODOS OS PRODUTOS CADASTRADOS E SUAS INFORMACOES
void listar_produtos(int tam, const registro *lista_produtos){
    printf("\nLista de Produto:\n");
    for (int loop = 0; loop < tam; loop++){
        printf("Produto: %s\n", lista_produtos[loop].nome);
        printf("Quantidade: %d\n", lista_produtos[loop].quantidade);
        printf("Codigo: %d\n", lista_produtos[loop].codigo);
        printf("Prioridade: ");
        exibir_prioridade_produto(lista_produtos, loop);
        printf("\n");
    }
}

//PESQUISA UM PRODUTO PELO NOME E EXIBE SEUS DADOS
void pesquisar_produto(const registro *lista_produtos, int tam){
    char nome_produtos[TAM_NOME];
    int encontrado = 0;
    printf("\nPesquisar produto:\n");
    printf("Digite o nome do produto que deseja ver:\n");
    scanf(" %49[^\n]",nome_produtos);

    for (int loop = 0; loop < tam; loop++){
        if (strcmp(nome_produtos, lista_produtos[loop].nome) == 0){
            printf("Produto: %s\n", lista_produtos[loop].nome);
            printf("Quantidade: %d\n", lista_produtos[loop].quantidade);
            printf("Codigo: %d\n", lista_produtos[loop].codigo);
            printf("Prioridade: ");
            exibir_prioridade_produto(lista_produtos, loop);
            encontrado = 1;
        }
    }

    if (encontrado == 0){
        printf("Produto nao encontrado.\n");
    }
}

//EXCLUI UM PRODUTO E SEU CHAMADO CORRESPONDENTE PELO NOME
int excluir_produto(registro *lista_produtos, chamados *lista_chamados, int tam, int *quant){
    char nome_temp[TAM_NOME];
    printf("\nDigite o nome do Produto que deseja excluir:\n");
    do {
        scanf(" %49[^\n]", nome_temp);
        if (strlen(nome_temp) == 0){
            printf("Necessario preencher o espaco\n");
        }
    } while (strlen(nome_temp) == 0);

    for (int loop = 0; loop < tam; loop++){
        if (strcmp(nome_temp, lista_produtos[loop].nome) == 0){
            if (lista_chamados[loop].chamado == ATENDIDO && *quant > 0){
                (*quant)--;
            }
            for (int loop2 = loop; loop2 < tam - 1; loop2++){
                lista_produtos[loop2] = lista_produtos[loop2 + 1];
                lista_chamados[loop2] = lista_chamados[loop2 + 1];
            }
            return 1;
        }
    }
    return 0;
}

//CONSULTA E EXIBE O ULTIMO CHAMADO ATENDIDO NA PILHA
void consultar_ultimo_atendimento(const pilha_chamados *pilha){
    chamados ultimo;
    if (consultar_ultimo(pilha, &ultimo) == 0){
        printf("\nSem chamados atendidos.\n");
        return;
    }
    printf("\nNome do produto: %s\n", ultimo.nome_produtos);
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

//LISTA TODOS OS CHAMADOS E SEUS RESPECTIVOS STATUS
void listar_chamados(const chamados *lista_chamados, int tam){
    printf("\nListando todos os chamados:\n");
    for (int loop = 0; loop < tam; loop++){
        printf("Nome do produto: %s\n", lista_chamados[loop].nome_produtos);
        printf("Prioridade: ");
        exibir_prioridade_chamado(lista_chamados, loop);
        if (lista_chamados[loop].chamado == ATENDIDO){
            printf("Status: ATENDIDO\n");
        } else {
            printf("Status: NAO ATENDIDO\n");
        }
        printf("\n");
    }
}

//CADASTRA O NOME DO PRODUTO EVITANDO NOMES DUPLICADOS OU VAZIOS
void cadastrar_nome(registro *lista_produtos, chamados *lista_chamados, int tam, int tam2, const char *palavra){
    char nome_temp[TAM_NOME];
    int duplicado;

    printf("\nInsira o %s do produto:\n", palavra);
    do {
        duplicado = 0;
        do {
            scanf(" %49[^\n]", nome_temp);
            if (strlen(nome_temp) == 0){
                printf("Necessario preencher o espaco\n");
            }
        } while (strlen(nome_temp) == 0);

        for (int loop = 0; loop < tam; loop++){
            if (strcmp(nome_temp, lista_produtos[loop].nome) == 0){
                printf("Nome pertencente a outro produto\n");
                duplicado = 1;
                break;
            }
        }
    } while (duplicado);

    strcpy(lista_chamados[tam2].nome_produtos, nome_temp);
    strcpy(lista_produtos[tam].nome, nome_temp);
}

//CADASTRA O CODIGO IDENTIFICADOR DO PRODUTO
void cadastrar_codigo(registro *lista_produtos, int tam, const char palavra[50]){
    printf("Insira o %s do produto:\n", palavra);
    do {
        scanf("%d", &lista_produtos[tam].codigo);
        if (lista_produtos[tam].codigo <= 0){
            printf("Necessario preencher o espaco\n");
        }
    } while (lista_produtos[tam].codigo <= 0);
}

//CADASTRA A QUANTIDADE DISPONIVEL DO PRODUTO
void cadastrar_quantidade(registro *lista_produtos, int tam, const char palavra[50]){
    printf("Insira a %s de produtos:\n", palavra);
    do {
        scanf("%d", &lista_produtos[tam].quantidade);
        if (lista_produtos[tam].quantidade <= 0){
            printf("Quantidade invalida. Digite um numero inteiro positivo:\n");
        }
    } while (lista_produtos[tam].quantidade <= 0);
}

//DEFINE A PRIORIDADE DO PRODUTO E INICIALIZA O STATUS DO CHAMADO
void cadastrar_prioridade(registro *lista_produtos, chamados *lista_chamados, int tam){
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
            lista_produtos[tam].Produto = NORMAL;
            break;
        case 2:
            lista_produtos[tam].Produto = PRIORITARIO;
            break;
        case 3:
            lista_produtos[tam].Produto = URGENTE;
            break;
    }
    lista_chamados[tam].prioridade = lista_produtos[tam].Produto;
    lista_chamados[tam].chamado = NAO_ATENDIDO;
}

//ATUALIZA NOME, QUANTIDADE, PRIORIDADE OU CODIGO DE UM PRODUTO EXISTENTE
void atualizar_produto(registro *lista_produtos, chamados *lista_chamados, int tam){
    char nome_produtos[TAM_NOME];
    int encontrado = 0;

    printf("Pesquisar produto\nDigite o nome do produto que deseja atualizar:\n");
    scanf(" %49[^\n]", nome_produtos);

    for (int loop = 0; loop < tam; loop++){
        if (strcmp(nome_produtos, lista_produtos[loop].nome) == 0){
            int opcao_troca;
            encontrado = 1;

            printf("\nDigite 1 para trocar nome:\n");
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
                    strcpy(aux, lista_produtos[loop].nome);
                    cadastrar_nome(lista_produtos, lista_chamados, loop, loop, "novo nome");
                    printf("Troca realizada com sucesso!\n%s -> %s\n", aux, lista_produtos[loop].nome);
                    break;
                }
                case 2: {
                    int aux = lista_produtos[loop].quantidade;
                    cadastrar_quantidade(lista_produtos, loop, "nova quantidade");
                    printf("Troca realizada com sucesso!\n%d -> %d\n", aux, lista_produtos[loop].quantidade);
                    break;
                }
                case 3: {
                    if (lista_chamados[loop].chamado == ATENDIDO){
                        printf("Chamado ja atendido, impossivel alteracao\n");
                    } else {
                        status aux = lista_produtos[loop].Produto;
                        cadastrar_prioridade(lista_produtos, lista_chamados, loop);
                        printf("Troca realizada com sucesso!\n%d -> %d\n", aux, lista_produtos[loop].Produto);
                        bubble_sort(lista_produtos, lista_chamados, tam);
                    }
                    break;
                }
                case 4: {
                    int aux = lista_produtos[loop].codigo;
                    cadastrar_codigo(lista_produtos, loop, "novo codigo");
                    printf("Troca realizada com sucesso: %d -> %d\n", aux, lista_produtos[loop].codigo);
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

//ATENDE OS CHAMADOS PENDENTES POR ORDEM DE PRIORIDADE E REGISTRA NA PILHA
void atender_chamado(chamados *lista_chamados, int *quant, int tam, pilha_chamados *Pilha){
    char resp;

    for (int loop = 0; loop < tam; loop++){
        if (lista_chamados[loop].chamado == NAO_ATENDIDO){
            if (verificar_pilha_cheia(Pilha)){
                printf("\nPilha cheia durante o atendimento. Remova algum chamado para continuar.\n");
                break;
            }
            printf("\nAtendendo chamado:\n");
            printf("Nome do produto: %s\n", lista_chamados[loop].nome_produtos);
            printf("Prioridade: ");
            exibir_prioridade_chamado(lista_chamados, loop);

            if (empilhar(Pilha, lista_chamados[loop]) == 0){
                printf("Nao foi possivel registrar o atendimento na pilha.\n");
                break;
            }
            lista_chamados[loop].chamado = ATENDIDO;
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
int salvar_relatorio(int quant,int tam,int tam2){
    FILE *relatorio;
    relatorio = fopen("Relatorio.txt", "w");
    if (relatorio == NULL){
        return 0;
    }
    fprintf(relatorio, "Numero de Produtos registrados: %d\n", tam);
    fprintf(relatorio, "Numero de chamados registrados: %d\n", tam2);
    fprintf(relatorio, "Quantidade de chamados atendidos: %d\n", quant);
    fprintf(relatorio, "Quantidade de chamados nao atendidos: %d\n",tam2 - quant);         
    fclose(relatorio);
    return 1;
}
