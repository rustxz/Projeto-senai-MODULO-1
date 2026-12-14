#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Declaracao_algoritmo_produtos.h"

//MOSTRA A PRIORIDADE DO PRODUTO
void exibir_prioridade_produto(const registro *p, int posicao){
    if (p[posicao].Produto == URGENTE){
        printf("URGENTE\n");
    } else if (p[posicao].Produto == PRIORITARIO){
        printf("PRIORITARIO\n");
    } else {
        printf("NORMAL\n");
    }
}

//MOSTRA A PRIORIDADE DO CHAMADO
void exibir_prioridade_chamado(const chamados *p, int posicao){
    if (p[posicao].prioridade == URGENTE){
        printf("URGENTE\n");
    } else if (p[posicao].prioridade == PRIORITARIO){
        printf("PRIORITARIO\n");
    } else {
        printf("NORMAL\n");
    }
}

//ORDENA AS STRUCTS
void bubble_sort(registro equipamentos[], chamados c[], int tam){
    for (int loop = 0; loop < tam - 1; loop++){
        for (int loop2 = 0; loop2 < tam - 1 - loop; loop2++){
            if (equipamentos[loop2].Produto < equipamentos[loop2 + 1].Produto){
                registro aux_produto = equipamentos[loop2];
                equipamentos[loop2] = equipamentos[loop2 + 1];
                equipamentos[loop2 + 1] = aux_produto;

                chamados aux_chamado = c[loop2];
                c[loop2] = c[loop2 + 1];
                c[loop2 + 1] = aux_chamado;
            }
        }
    }
}

//AUMENTA E DIMINUI O VETOR POR MEIO DE REALLOC CONFORME A DEMANDA
void aumentar_ou_diminuir_struct(registro **p, chamados **p2, int tam, int tam2){
    if (tam > 0){
        registro *temp_p = realloc(*p, (size_t)tam * sizeof(registro));
        if (temp_p != NULL){
            *p = temp_p;
        }
    } else {
        free(*p);
        *p = NULL;
    }

    if (tam2 > 0){
        chamados *temp_p2 = realloc(*p2, (size_t)tam2 * sizeof(chamados));
        if (temp_p2 != NULL){
            *p2 = temp_p2;
        }
    } else {
        free(*p2);
        *p2 = NULL;
    }
}

//SALVA OS DADOS PARA USAR NA PROXIMA VEZ QUE EXECUTAR O PROGRAMA
void salvar(int tam, int tam2, int tam3, const registro *p, const chamados *p2){
    FILE *arquivo = fopen("Lista de Produto e chamados.dat", "wb");
    if (arquivo == NULL){
        printf("Erro ao abrir o arquivo para salvar os dados.\n");
        return;
    }
    fwrite(&tam, sizeof(int), 1, arquivo);
    fwrite(&tam2, sizeof(int), 1, arquivo);
    fwrite(&tam3, sizeof(int), 1, arquivo);
    if (tam > 0){
        fwrite(p, sizeof(registro), (size_t)tam, arquivo);
    }
    if (tam2 > 0){
        fwrite(p2, sizeof(chamados), (size_t)tam2, arquivo);
    }
    fclose(arquivo);
}

//PUXA OS DADOS DO ARQUIVO .DAT PARA USAR NO SISTEMA
void carregar(int *tam, int *tam2, int *tam3, registro **p, chamados **p2){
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
    aumentar_ou_diminuir_struct(p, p2, *tam, *tam2);

    if (*tam > 0){
        fread(*p, sizeof(registro), (size_t)(*tam), arquivo);
    }
    if (*tam2 > 0){
        fread(*p2, sizeof(chamados), (size_t)(*tam2), arquivo);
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
void remover_ultimo(pilha_chamados *p, chamados *C, int tam, int *quant_atendidos){
    chamados removido = p->itens[p->topo--];
    for (int loop = 0; loop < tam; loop++){
        if (strcmp(removido.nome_produtos, C[loop].nome_produtos) == 0){
            printf("Nome do produto: %s\n", C[loop].nome_produtos);
            printf("Prioridade: ");
            exibir_prioridade_chamado(C, loop);
            printf("Status: ATENDIDO -> NAO ATENDIDO\n");
            C[loop].chamado = NAO_ATENDIDO;
            if (*quant_atendidos > 0){
                (*quant_atendidos)--;
            }
            printf("Removido da pilha com sucesso!\n");
            break;
        }
    }
}
