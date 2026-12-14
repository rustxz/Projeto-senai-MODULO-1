#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PILHA 100
#define TAM_NOME 50

int quant_produtos = 0;
int quant_chamados = 0;
int quant_chamados_atendidos = 0;

typedef enum {
    URGENTE = 3,
    PRIORITARIO = 2,
    NORMAL = 1
} status;

typedef enum {
    ATENDIDO = 0,
    NAO_ATENDIDO = 1
} status_chamado;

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

void exibir_prioridade_produto(const registro *p, int posicao){
    if (p[posicao].Produto == URGENTE){
		printf("URGENTE\n");
	}else if (p[posicao].Produto == PRIORITARIO){
		printf("PRIORITARIO\n");
	}else{
		printf("NORMAL\n");
	}
}

void exibir_prioridade_chamado(const chamados *p, int posicao){
    if (p[posicao].prioridade == URGENTE){
		printf("URGENTE\n");
	}else if (p[posicao].prioridade == PRIORITARIO){
		printf("PRIORITARIO\n");
	}else{
		printf("NORMAL\n");
	}
}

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

void inicializar_pilha(pilha_chamados *p){
    p->topo = -1;
}

int verificar_pilha_vazia(const pilha_chamados *p){
    return p->topo == -1;
}

int verificar_pilha_cheia(const pilha_chamados *p){
    return p->topo >= MAX_PILHA - 1;
}

int empilhar(pilha_chamados *p, chamados c){
    if (verificar_pilha_cheia(p)){
		return 0;
	}
    p->itens[++p->topo] = c;
    return 1;
}

int consultar_ultimo(const pilha_chamados *p, chamados *ultimo){
    if (verificar_pilha_vazia(p)){
        return 0;
    }
        
    *ultimo = p->itens[p->topo];
    return 1;
}

void remover_ultimo(pilha_chamados *p, chamados *C, int tam, int *quant_atendidos){
    chamados removido = p->itens[p->topo--];
    for (int loop = 0; loop < tam; loop++){
        if (strcmp(removido.nome_produtos, C[loop].nome_produtos) == 0 ){
            printf("Nome do produto: %s\n", C[loop].nome_produtos);
            printf("Prioridade: ");
            exibir_prioridade_chamado(C, loop);
            printf("Status: ATENDIDO -> NAO ATENDIDO\n");
            C[loop].chamado = NAO_ATENDIDO;
            if (*quant_atendidos > 0){
                (*quant_atendidos)--;
            }
            printf("Removido da pilha com sucesso!\n");
            
        }
    }
}

void aumentar_ou_diminuir_struct(registro **p, chamados **p2, int tam, int tam2){
   *p2 = realloc(*p2,(size_t)tam2 * sizeof(chamados));
    *p = realloc(*p,(size_t)tam * sizeof(registro));
}

void salvar(int tam, int tam2, int tam3, const registro *p, const chamados *p2){
    FILE *arquivo = fopen("Lista de Produto e chamados.dat", "wb");
    if (arquivo == NULL){
        printf("Erro ao abrir o arquivo para salvar os dados.\n");
        return;
    }
    fwrite(&tam,sizeof(int),1,arquivo);
    fwrite(&tam2,sizeof(int),1,arquivo); 
    fwrite(&tam3,sizeof(int),1,arquivo) ;
    fwrite(p,sizeof(registro),(size_t)tam,arquivo);
    fwrite(p2,sizeof(chamados),(size_t)tam2,arquivo);
    fclose(arquivo);
}

void carregar(int *tam, int *tam2, int *tam3, registro **p, chamados **p2){
    FILE *arquivo = fopen("Lista de Produto e chamados.dat", "rb");
    if (arquivo == NULL) {
        *tam = 0;
        *tam2 = 0;
        *tam3 = 0;
        return;
    }

    fread(tam, sizeof(int), 1, arquivo);
    fread(tam2, sizeof(int), 1, arquivo);
    fread(tam3, sizeof(int), 1, arquivo);
	aumentar_ou_diminuir_struct(p,p2,*tam,*tam2);

    if (*tam > 0) {
        fread(*p, sizeof(registro), (size_t)(*tam), arquivo);
    }
    if (*tam2 > 0) {
        fread(*p2, sizeof(chamados), (size_t)(*tam2), arquivo);
    }
    fclose(arquivo);
}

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

int excluir_produto(registro *p,chamados *p2,int tam,int *quant){
	char nome_temp[TAM_NOME];
	printf ("Digite o nome do Produto que deseja  excluir: \n");
	do{
		scanf (" %49[^\n]",nome_temp);
		if (strlen(nome_temp) == 0){
			printf ("Necessario preencher o espaco \n");
		}
	}while(strlen(nome_temp) == 0);
	
	for (int loop = 0;loop < tam;loop++){
		if (strcmp(nome_temp, p[loop].nome) == 0){
			if (p2[loop].chamado == ATENDIDO){
				(*quant)--;
			}
			for (int loop2 = loop;loop2 < tam - 1;loop2++){
				p[loop2] = p[loop2 + 1];
				p2[loop2] = p2[loop2 + 1];
			}
			return 1;
		}
	}
	return 0;
}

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
	}else{
		printf("NORMAL\n");
	}
    printf("Status: ATENDIDO\n");    
}

void listar_chamados(const chamados *p, int tam){
    printf("Listando todos os chamados:\n");
    for (int loop = 0; loop < tam; loop++){
        printf("Nome do produto: %s\n", p[loop].nome_produtos);
        printf("Prioridade: ");
        exibir_prioridade_chamado(p, loop);
        if (p[loop].chamado == ATENDIDO){
			printf("Status: ATENDIDO\n");
		}else{
			printf("Status: NAO ATENDIDO\n");
		}
        printf("\n");
    }
}

void cadastrar_nome(registro *p, chamados *p2, int tam, int tam2, const char *palavra){
    char nome_temp[TAM_NOME];
    int duplicado;
    printf("Insira o %s do produto:\n", palavra);
    do {
        duplicado = 0;
        do {
            scanf(" %49[^\n]", nome_temp);
            if (strlen(nome_temp) == 0) {
                printf("Necessario preencher o espaco\n");
            }
        } while (strlen(nome_temp) == 0);
        for (int loop = 0; loop < tam; loop++) {
            if (strcmp(nome_temp, p[loop].nome) == 0) {
                printf("Nome pertencente a outro produto\n");
                duplicado = 1;
                break;
            }
        }
    } while (duplicado);
    strcpy(p2[tam2].nome_produtos, nome_temp);
    strcpy(p[tam].nome, nome_temp);
}

void cadastrar_codigo(registro *p,int tam,const char palavra[50]){
	printf ("Insira o %s do produto: \n",palavra);
	do{
		scanf ("%d",&p[tam].codigo);
		if (p[tam].codigo <= 0){
			printf ("Necessario preencher o espaco \n");
		}
	}while (p[tam].codigo <= 0);
}

void cadastrar_quantidade(registro *p,int tam,const char palavra[50]){
	printf ("Insira a %s de produtos: \n",palavra);
	do{
		scanf ("%d",& p[tam].quantidade);
		if( p[tam].quantidade <= 0){
			printf("Quantidade invalida. Digite um numero inteiro positivo:\n");
		}	
	}while ( p[tam].quantidade <= 0);
}

void cadastrar_prioridade(registro *p,chamados *p2,int tam){
	printf ("Digite 1 para Normal: \n");
	printf ("Digite 2 para Prioritario: \n");
	printf ("Digite 3 para Urgente: \n");
	int opcao;
	do{
		scanf ("%d",&opcao);
		if (opcao > 3 || opcao < 1){
			printf ("Opcao invalida\n");
		}
	}while (opcao > 3 || opcao < 1);
		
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
	p2[tam].prioridade =  p[tam].Produto;
	p2[tam].chamado = NAO_ATENDIDO;
}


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
            do{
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
					if (p2[loop].chamado == 0){
						printf ("Chamado ja atendido,impossivel alteracao\n");
					}else{
						status aux = p[loop].Produto;
						cadastrar_prioridade(p,p2,loop);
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
            do{
                scanf(" %c", &resp);
                resp = toupper(resp);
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

int main(){
    registro *Produto = NULL;
    chamados *Chamados_registrados = NULL;
    pilha_chamados pilha;
    inicializar_pilha(&pilha);
    carregar(&quant_produtos, &quant_chamados, &quant_chamados_atendidos,&Produto, &Chamados_registrados);
	int menu;
    do{
		printf("\nMENU DE ATENDIMENTO\n");
        printf("Digite 1 para cadastrar Produto e registrar chamado\n");
        printf("Digite 2 para listar Produtos\n");
        printf("Digite 3 para pesquisar Produtos\n");
        printf("Digite 4 para atualizar Produtos\n");
        printf("Digite 5 para excluir Produtos\n");
        printf("Digite 6 para atender chamado\n");
        printf("Digite 7 para consultar ultimo atendimento\n");
        printf("Digite 8 para desfazer ultimo registro\n");
        printf("Digite 9 para listar chamados\n");
        printf("Digite 10 para Gerar relatorio\n");
        printf("Digite 0 para sair\n");

        do{
            scanf("%d", &menu);
			if (menu < 0 || menu > 10){
                printf("Opcao invalida.\n");
            }
        }while (menu < 0 || menu > 10);

        switch (menu){
            case 1:
                aumentar_ou_diminuir_struct(&Produto, &Chamados_registrados,quant_produtos + 1, quant_chamados + 1);  
                cadastrar_nome(Produto, Chamados_registrados, quant_produtos,quant_chamados, "nome");            
                cadastrar_quantidade(Produto, quant_produtos, "quantidade");
                cadastrar_codigo(Produto, quant_produtos, "codigo");
                cadastrar_prioridade(Produto, Chamados_registrados,quant_produtos);                      
                quant_produtos++;
                quant_chamados++;
                bubble_sort(Produto, Chamados_registrados, quant_produtos);
                system ("pause");
				break;

            case 2:
                if (quant_produtos > 0){
                    listar_produtos(quant_produtos, Produto);
                }else{
                    printf("Sem equipamentos registrados.\n");
                }
				system ("pause");
				break;

            case 3:
                if (quant_produtos > 0){
                    pesquisar_produto(Produto, quant_produtos);
                }else{
                    printf("Sem equipamentos registrados.\n");
                }
				system ("pause");
				break;

            case 4:
                if (quant_produtos > 0){
                    atualizar_produto(Produto, Chamados_registrados, quant_produtos);
                }else{
                    printf("Sem equipamentos registrados.\n");
				}
				system ("pause");
				break;

            case 5:
                if (quant_produtos > 0){
                    if (excluir_produto(Produto, Chamados_registrados, quant_produtos, &quant_chamados_atendidos) == 1){
						quant_produtos--;
                    	quant_chamados--;
						printf("Produto excluido com sucesso!\n");
						aumentar_ou_diminuir_struct(&Produto, &Chamados_registrados,quant_produtos, quant_chamados);
					}else{
						printf ("Equipamento nao encontrado\n");
					}                   
                }else{
                    printf("Sem equipamentos registrados.\n");
                }
                system ("pause");
				break;

            case 6:
                if (quant_chamados > 0){
                    atender_chamado(Chamados_registrados, &quant_chamados_atendidos,quant_chamados, &pilha);                     
				}else{
                    printf("Sem chamados registrados.\n");
				}
				system ("pause");
				break;

            case 7:
                consultar_ultimo_atendimento(&pilha);
                system ("pause");
				break;

            case 8:
                if (verificar_pilha_vazia(&pilha)){
                    printf("Sem chamados atendidos.\n");
                }else{
                    remover_ultimo(&pilha, Chamados_registrados, quant_chamados,&quant_chamados_atendidos);                    
                }
				system ("pause");
				break;

            case 9:
                if (quant_chamados > 0){
                    listar_chamados(Chamados_registrados, quant_chamados);
                }else{
                    printf("Sem chamados registrados.\n");
				}
				system ("pause");
				
				break;

            case 10: {
                FILE *relatorio;
                printf("Numero de Produtos registrados: %d\n", quant_produtos);
                printf("Numero de chamados registrados: %d\n", quant_chamados);
                printf("Quantidade de chamados atendidos: %d\n", quant_chamados_atendidos);
                printf("Quantidade de chamados nao atendidos: %d\n",quant_chamados - quant_chamados_atendidos);
                relatorio = fopen("Relatorio.txt", "w");
                if (relatorio == NULL){
                    printf("Erro ao criar o relatorio.\n");
                    break;
                }
                fprintf(relatorio, "Numero de Produtos registrados: %d\n", quant_produtos);
                fprintf(relatorio, "Numero de chamados registrados: %d\n", quant_chamados);
                fprintf(relatorio, "Quantidade de chamados atendidos: %d\n", quant_chamados_atendidos);
                fprintf(relatorio, "Quantidade de chamados nao atendidos: %d\n",quant_chamados - quant_chamados_atendidos);         
                fclose(relatorio);
				system ("pause");
                break;
            }

            case 0:
				printf("Saindo...\n");
                salvar(quant_produtos, quant_chamados, quant_chamados_atendidos,Produto, Chamados_registrados);
                break;
        }
    } while (menu != 0);

    free(Produto);
    free(Chamados_registrados);
    return 0;
}
