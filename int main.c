#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Declaracao_algoritmo_produtos.h"

int quant_produtos = 0;
int quant_chamados = 0;
int quant_chamados_atendidos = 0;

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
