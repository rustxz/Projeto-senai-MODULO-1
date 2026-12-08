#ifndef DECLARACAO_H
#define DECLARACAO_H

#define MAX_PILHA 100
#define TAM_NOME 50

//variaveis
extern int quant_produtos;
extern int quant_chamados;
extern int quant_chamados_atendidos;

//enum
typedef enum {
    URGENTE = 3,
    PRIORITARIO = 2,
    NORMAL = 1
} status;

typedef enum {
    ATENDIDO = 0,
    NAO_ATENDIDO = 1
} status_chamado;

//structs
typedef struct {
    char nome_produtos[TAM_NOME];
    status_chamado chamado;
    status prioridade;
} chamados;

typedef struct {
    char nome[TAM_NOME];
    int quantidade;
    int codigo;
    status Produto;
} registro;

typedef struct {
    chamados itens[MAX_PILHA];
    int topo;
} pilha_chamados;

//funcoes auxiliares
void exibir_prioridade_produto(const registro *p, int posicao);
void exibir_prioridade_chamado(const chamados *p, int posicao);
void bubble_sort(registro equipamentos[], chamados c[], int tam);
void aumentar_ou_diminuir_struct(registro **p, chamados **p2, int tam, int tam2);
void salvar(int tam, int tam2, int tam3, const registro *p, const chamados *p2);
void carregar(int *tam, int *tam2, int *tam3, registro **p, chamados **p2);

//funcoes pilha
void inicializar_pilha(pilha_chamados *p);
int verificar_pilha_vazia(const pilha_chamados *p);
int verificar_pilha_cheia(const pilha_chamados *p);
int empilhar(pilha_chamados *p, chamados c);
int consultar_ultimo(const pilha_chamados *p, chamados *ultimo);
void remover_ultimo(pilha_chamados *p, chamados *C, int tam, int *quant_atendidos);

//funcoes principais
void listar_produtos(int tam, const registro *p);
void pesquisar_produto(const registro *p, int tam);
int excluir_produto(registro *p, chamados *p2, int tam, int *quant);
void consultar_ultimo_atendimento(const pilha_chamados *p);
void listar_chamados(const chamados *p, int tam);
void cadastrar_nome(registro *p, chamados *p2, int tam, int tam2, const char *palavra);
void cadastrar_codigo(registro *p, int tam, const char palavra[50]);
void cadastrar_quantidade(registro *p, int tam, const char palavra[50]);
void cadastrar_prioridade(registro *p, chamados *p2, int tam);
void atualizar_produto(registro *p, chamados *p2, int tam);
void atender_chamado(chamados *p, int *quant, int tam, pilha_chamados *Pilha);

#endif
