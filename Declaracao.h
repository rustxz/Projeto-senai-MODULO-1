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
void exibir_prioridade_produto(const registro *lista_produtos, int posicao);
void exibir_prioridade_chamado(const chamados *lista_chamados, int posicao);
void bubble_sort(registro lista_produtos[], chamados lista_chamados[], int tam);
void aumentar_ou_diminuir_struct(registro **lista_produtos, chamados **lista_chamados, int tam, int tam2);
void salvar(int tam, int tam2, int tam3, const registro *lista_produtos, const chamados *lista_chamados);
void carregar(int *tam, int *tam2, int *tam3, registro **lista_produtos, chamados **lista_chamados);

//funcoes pilha
void inicializar_pilha(pilha_chamados *p);
int verificar_pilha_vazia(const pilha_chamados *p);
int verificar_pilha_cheia(const pilha_chamados *p);
int empilhar(pilha_chamados *p, chamados c);
int consultar_ultimo(const pilha_chamados *p, chamados *ultimo);
void remover_ultimo(pilha_chamados *p, chamados *lista_chamados, int tam, int *quant_atendidos);

//funcoes principais
void listar_produtos(int tam, const registro *lista_produtos);
void pesquisar_produto(const registro *lista_produtos, int tam);
void consultar_ultimo_atendimento(const pilha_chamados *pilha);
void listar_chamados(const chamados *lista_chamados, int tam);
void cadastrar_nome(registro *lista_produtos, chamados *lista_chamados, int tam, int tam2, const char *palavra);
void cadastrar_codigo(registro *lista_produtos, int tam, const char palavra[50]);
void cadastrar_quantidade(registro *lista_produtos, int tam, const char palavra[50]);
void cadastrar_prioridade(registro *lista_produtos, chamados *lista_chamados, int tam);
void atualizar_produto(registro *lista_produtos, chamados *lista_chamados, int tam);
void atender_chamado(chamados *lista_chamados, int *quant, int tam, pilha_chamados *Pilha);
int salvar_relatorio(int quant,int tam,int tam2);
int excluir_produto(registro *lista_produtos, chamados *lista_chamados, int tam, int *quant);
#endif
