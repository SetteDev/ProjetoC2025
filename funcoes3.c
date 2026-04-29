#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include"cabecalho.h"

void Vender(Produto estoque[])
{
	int opcao,codigo,quant,i,achouprod=0,totalprodvenda=0,j,k;
	float total=0,valorpago,caixa=1000;
	struct tm* dthr;
	time_t tempo;
	system("cls");
	printf("--------------------------------------------Venda--------------------------------------------\n");
	do
	{
		printf("Codigo do produto:");
		while(scanf("%d",&codigo)!=1)
		{
			printf("Codigo invalido\n");
			fflush(stdin);
		}		
		do
		{
			for(i=0;i<CAPESTOQ;i++)
			{
				if(estoque[i].codigo==codigo)
				{
					achouprod=1;
					printf("\nProduto: %s\n",estoque[i].nome);
					printf("Preco unitario: %.2f\n",estoque[i].preco);
					printf("Quantidade do produto:");
					scanf("%d",&quant);
					if(estoque[i].quantidade>=quant)
					{
						historico[totalvendas].produtos[totalprodvenda].quantidade=quant;
						historico[totalvendas].produtos[totalprodvenda].codigo=codigo;
						strcpy(historico[totalvendas].produtos[totalprodvenda].nome,estoque[i].nome);
						historico[totalvendas].produtos[totalprodvenda].ptot=estoque[i].preco*quant;
						totalprodvenda++;
						historico[totalvendas].totalvendidos=totalprodvenda;
						total+=(estoque[i].preco*quant);
						estoque[i].quantidade-=quant;
						Salvar(estoque);
						printf("Valor: %.2f\n\n", estoque[i].preco*quant);
						break;
					}
					else	 
					{	
						printf("Nao ha %s suficiente no estoque, realize a compra novamente\n",estoque[i].nome);
						system("pause");
						Vendas(estoque);
						break;
					}
				}
			}
			if(achouprod==0)
			{
				printf("Produto nao encontrado, insira o codigo novamente\n");
		    	while(scanf("%d",&codigo)!=1)
				{
					printf("Codigo invalido\n");
					fflush(stdin);
				}		
			}
		}while(achouprod==0);
		printf("[1] - Inserir mais um produto\n");
		printf("[2] - Finalizar compra\n");
		do
		{
			scanf("%d",&opcao);
			if(opcao!=1 && opcao!=2)
			{
				printf("Insira uma opcao valida\n");
				fflush(stdin);
			}
		}while(opcao!=1 && opcao!=2);
		printf("\n");
	}while(opcao==1);
	system("cls");
	time(&tempo);
	dthr=localtime(&tempo);
	strftime(historico[totalvendas].data, 20, "%d/%m/%y %H:%M", dthr);
	printf("-------------------------------------------\n");
	for(k=0;k<totalprodvenda;k++)
	{
		printf("%dx %s - R$%.2f\n",historico[totalvendas].produtos[k].quantidade,historico[totalvendas].produtos[k].nome,historico[totalvendas].produtos[k].ptot);
	}
	printf("%s\n",historico[totalvendas].data);
	printf("-------------------------------------------\n");
	printf("Valor : R$%.2f\n",total);
	printf("Valor pago: R$");
	scanf("%f",&valorpago);
	caixa+=valorpago;
	if(valorpago>=total && caixa>=(valorpago-total))
	{
		printf("Troco: R$%.2f\n", valorpago-total);
		caixa-=(valorpago-total);
		historico[totalvendas].valor=total;
		totalvendas++;
		Salvarvenda();
	}
	else 
	{
		printf("Valor pago ou troco insuficiente, compra cancelada\n");	
		caixa-=valorpago;
		Cancelarvenda();
		system("pause");
		Vendas(estoque);
	}
	printf("\n[1] - Realizar Nova Compra\n");
	printf("[2] - Sair\n");
	do
	{
		scanf("%d",&opcao);
		switch(opcao)
		{
			case 1: Vender(estoque);break;
			case 2: Vendas(estoque);break;
			default:
			printf("Insira uma opcao valida\n");
			fflush(stdin);
		}
	}while(opcao!=1 && opcao!=2);	
}

void Relatorio(Produto estoque[])
{
	int i,j;
	system("cls");
	for(i=0;i<totalvendas;i++)
	{
		if(historico[i].totalvendidos)
		{
			printf("-------------------------------------------\n");
			printf("%s\n",historico[i].data);
			for(j=0;j<historico[i].totalvendidos;j++)
			{
				printf("%dx %s - cod %d - R$%.2f\n",historico[i].produtos[j].quantidade,historico[i].produtos[j].nome,historico[i].produtos[j].codigo,historico[i].produtos[j].ptot);
			}
			printf("Valor total: R$%.2f\n",historico[i].valor);
			printf("-------------------------------------------\n");
		}
	}
	system("pause");
	Menu(estoque);
}