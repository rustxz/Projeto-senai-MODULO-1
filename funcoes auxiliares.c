#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Declaracao_algoritmo_produtos.h"

//MOSTRA A PRIORIDADE DO PRODUTO
void exibir_prioridade_produto(const registro *lista_produtos, int posicao){
    if (lista_produtos[posicao].Produto == URGENTE){
        printf("URGENTE\n");
    } else if (lista_produtos[posicao].Produto == PRIORITARIO){
        printf("PRIORITARIO\n");
    } else {
        printf("NORMAL\n");
    }
}

//MOSTRA A PRIORIDADE DO CHAMADO
void exibir_prioridade_chamado(const chamados *lista_chamados, int posicao){
    if (lista_chamados[posicao].prioridade == URGENTE){
        printf("URGENTE\n");
    } else if (lista_chamados[posicao].prioridade == PRIORITARIO){
        printf("PRIORITARIO\n");
    } else {
        printf("NORMAL\n");
    }
}

//ORDENA AS STRUCTS
void bubble_sort(registro lista_produtos[], chamados lista_chamados[], int tam){
    for (int loop = 0; loop < tam - 1; loop++){
        for (int loop2 = 0; loop2 < tam - 1 - loop; loop2++){
            if (lista_produtos[loop2].Produto < lista_produtos[loop2 + 1].Produto){
                registro aux_produto = lista_produtos[loop2];
                lista_produtos[loop2] = lista_produtos[loop2 + 1];
                lista_produtos[loop2 + 1] = aux_produto;

                chamados aux_chamado = lista_chamados[loop2];
                lista_chamados[loop2] = lista_chamados[loop2 + 1];
                lista_chamados[loop2 + 1] = aux_chamado;
            }
        }
    }
}

//AUMENTA E DIMINUI O VETOR POR MEIO DE REALLOC CONFORME A DEMANDA
void aumentar_ou_diminuir_struct(registro **lista_produtos, chamados **lista_chamados, int tam, int tam2){
    if (tam > 0){
        registro *temp_lista_produtos = realloc(*lista_produtos, (size_t)tam * sizeof(registro));
        if (temp_lista_produtos != NULL){
            *lista_produtos = temp_lista_produtos;
        }
    } else {
        free(*lista_produtos);
        *lista_produtos = NULL;
    }

    if (tam2 > 0){
        chamados *temp_lista_chamados = realloc(*lista_chamados, (size_t)tam2 * sizeof(chamados));
        if (temp_lista_chamados != NULL){
            *lista_chamados = temp_lista_chamados;
        }
    } else {
        free(*lista_chamados);
        *lista_chamados = NULL;
    }
}

//SALVA OS DADOS PARA USAR NA PROXIMA VEZ QUE EXECUTAR O PROGRAMA
void salvar(int tam, int tam2, int tam3, const registro *lista_produtos, const chamados *lista_chamados){
    FILE *arquivo = fopen("Lista de Produto e chamados.dat", "wb");
    if (arquivo == NULL){
        printf("Erro ao abrir o arquivo para salvar os dados.\n");
        return;
    }
    fwrite(&tam, sizeof(int), 1, arquivo);
    fwrite(&tam2, sizeof(int), 1, arquivo);
    fwrite(&tam3, sizeof(int), 1, arquivo);
    if (tam > 0){
        fwrite(lista_produtos, sizeof(registro), (size_t)tam, arquivo);
    }
    if (tam2 > 0){
        fwrite(lista_chamados, sizeof(chamados), (size_t)tam2, arquivo);
    }
    fclose(arquivo);
}

//PUXA OS DADOS DO ARQUIVO .DAT PARA USAR NO SISTEMA
void carregar(int *tam, int *tam2, int *tam3, registro **lista_produtos, chamados **lista_chamados){
    FILE *arquivo = fopen("Lista de Produto e chamados.dat", "rb");
    if (arquivo == NULL){
        *tam = 0;
        *tam2 = 0;
        *tam3 = 0;
        return;
    }

    fread(tam, sizeof(int), 1, arquivo);
    fread(tam2, sizeof(int), 1, arquivo);
    fread(tam3, sizeof(int), 1, arquivo);
    aumentar_ou_diminuir_struct(lista_produtos, lista_chamados, *tam, *tam2);

    if (*tam > 0){
        fread(*lista_produtos, sizeof(registro), (size_t)(*tam), arquivo);
    }
    if (*tam2 > 0){
        fread(*lista_chamados, sizeof(chamados), (size_t)(*tam2), arquivo);
    }
    fclose(arquivo);
}

//SETA O TOPO DA PILHA COMO NULO
void inicializar_pilha(pilha_chamados *p){
    p->topo = -1;
}

//VERIFICA SE A PILHA ESTA NULA
int verificar_pilha_vazia(const pilha_chamados *p){
    return p->topo == -1;
}

//VERIFICA SE O LIMITE DA PILHA JA FOI ATENDIDO
int verificar_pilha_cheia(const pilha_chamados *p){
    return p->topo >= MAX_PILHA - 1;
}

//COLOCA CHAMADOS NA PILHA
int empilhar(pilha_chamados *p, chamados c){
    if (verificar_pilha_cheia(p)){
        return 0;
    }
    p->itens[++p->topo] = c;
    return 1;
}

//EXIBE O ULTIMO CHAMADO POSTO NA PILHA
int consultar_ultimo(const pilha_chamados *p, chamados *ultimo){
    if (verificar_pilha_vazia(p)){
        return 0;
    }
    *ultimo = p->itens[p->topo];
    return 1;
}

//REMOVE O ULTIMO CHAMADO POSTO NA PILHA
void remover_ultimo(pilha_chamados *p, chamados *lista_chamados, int tam, int *quant_atendidos){
    chamados removido = p->itens[p->topo--];
    for (int loop = 0; loop < tam; loop++){
        if (strcmp(removido.nome_produtos, lista_chamados[loop].nome_produtos) == 0){
            printf("Nome do produto: %s\n", lista_chamados[loop].nome_produtos);
            printf("Prioridade: ");
            exibir_prioridade_chamado(lista_chamados, loop);
            printf("Status: ATENDIDO -> NAO ATENDIDO\n");
            lista_chamados[loop].chamado = NAO_ATENDIDO;
            if (*quant_atendidos > 0){
                (*quant_atendidos)--;
            }
            printf("Removido da pilha com sucesso!\n");
            break;
        }
    }
}
