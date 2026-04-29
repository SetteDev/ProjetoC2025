#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"cabecalho.h"

void Verestoque(Produto estoque[])
{
	int i,quant=0;
	system("cls");
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].ocupado==1)
		{
			printf("------------------------------------------------------\n");
			printf("Nome: %s\n",estoque[i].nome);
			printf("Codigo: %d\n",estoque[i].codigo);
			printf("Preco: R$%.2f\n",estoque[i].preco);
			printf("Quantidade: %d\n",estoque[i].quantidade);
			printf("------------------------------------------------------\n");
			quant++;
		}
	}
	printf("Espacos ocupados no estoque: %d\n",quant);
	printf("Espacos disponiveis no estoque: %d\n",CAPESTOQ-quant);
	system("pause");
	Menu(estoque);
}

void Buscarproduto(Produto estoque[])
{
	int i,codigo,achouprod=0;
	system("cls");
	printf("---------------------------------------------Buscar Produto---------------------------------------------\n");
	printf("Insira o codigo do produto a ser localizado\n");
	while(scanf("%d",&codigo)!=1)
	{
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		fflush(stdin);
	}
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].codigo==codigo)
		{
			printf("--------------------------------------------\n");
			printf("Nome: %s\n",estoque[i].nome);
			printf("Preco: R$%.2f\n",estoque[i].preco);
			printf("Quantidade: %d\n",estoque[i].quantidade);
			printf("--------------------------------------------\n");
			achouprod=1;
			system("pause");
			Menu(estoque);
		}
	}
	if(achouprod==0)
	{  
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		fflush(stdin);
		system("pause");
		Menu(estoque);
	}
}

void Atn(Produto estoque[])
{
	int i,codigo,achouprod;
	char nome[30];
	system("cls");
	printf("Insira o codigo do produto a ser alterado\n");
    while(scanf("%d",&codigo)!=1)
	{
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		fflush(stdin);
	}	
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].codigo==codigo)
		{
			achouprod=1;
			printf("Nome atual: %s\n",estoque[i].nome);
			printf("Insira o novo nome\n");
			fflush(stdin);
			gets(nome);
			strcpy(estoque[i].nome, nome);
			Salvar(estoque);
			printf("Nome alterado com sucesso\n");
			system("pause");
			Menu(estoque);
		}
	}
	if(achouprod==0)
	{
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		system("pause");
		Atp(estoque);
	}
}

void Atp(Produto estoque[])
{
	int codigo,achouprod=0,i;
	float preco;
	system("cls");
	printf("Insira o codigo do produto a ser alterado\n");
    while(scanf("%d",&codigo)!=1)
	{
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		fflush(stdin);
	}
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].codigo==codigo)
		{
			achouprod=1;
			printf("Preco atual: R$%.2f\n",estoque[i].preco);
			printf("Insira o novo preco\n");
			scanf("%f",&preco);
			estoque[i].preco=preco;
			Salvar(estoque);
			printf("Preco alterado com sucesso\n");
			system("pause");
			Menu(estoque);
		}
	}
	if(achouprod==0)
	{
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		system("pause");
		Atp(estoque);
	}
}

void Atq(Produto estoque[])
{
	int codigo,achouprod=0,quant,i;
	system("cls");
	printf("Insira o codigo do produto a ser alterado\n");
	while(scanf("%d",&codigo)!=1)
	{
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		fflush(stdin);
	}
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].codigo==codigo && estoque[i].ocupado==1)
		{
			achouprod=1;
			printf("Quantidade: %d\n",estoque[i].quantidade);
			printf("Insira a nova quantidade\n");
			scanf("%d",&quant);
			estoque[i].quantidade=quant;
			Salvar(estoque);
			printf("Quantidade alterada com sucesso\n");
			system("pause");
			Menu(estoque);
		}
	}
	if(achouprod==0)
	{
		printf("Produto nao encontrado, certifique-se de que inseriu o codigo corretamente\n");
		system("pause");
		Atq(estoque);
	}
}

void Cadprod(Produto estoque[])
{
	int i,opcao,achouespaco=0,codigo,j;
	FILE* dados=fopen("estoque.txt","a");
	system("cls");
	system("title Cadastro");
	printf("-----------------------------Cadastro de Produto-----------------------------\n");
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].ocupado==0)
		{
			achouespaco=1;     
			printf("Codigo:");
			while(scanf("%d",&codigo)!=1)
			{
				printf("Codigo invalido\n");
				fflush(stdin);
			}
 			for(j=0;j<CAPESTOQ;j++)
 			{
 				if(codigo==estoque[j].codigo && estoque[j].ocupado==1)
 				{
 					printf("Ja existe um produto com esse codigo, insira um codigo nao utilizado\n");
 					system("pause");
 					Estoque(estoque);
 					break;
				}
			}
			estoque[i].codigo=codigo;
			printf("Nome:");
			fflush(stdin);
			gets(estoque[i].nome); 
			printf("Preco:");
			scanf("%f",&estoque[i].preco);
			printf("Quantidade:");
			scanf("%d",&estoque[i].quantidade);
			estoque[i].ocupado=1;
			printf("Produto cadastrado com sucesso\n");
			fprintf(dados, "%s;%d;%f;%d;%d\n", estoque[i].nome,estoque[i].codigo,estoque[i].preco,estoque[i].quantidade,estoque[i].ocupado);
			fclose(dados);
			break;
		}
	}
	if(achouespaco==0)
	{
		printf("Nao ha espaco disponivel no estoque\n");
		fclose(dados);
		system("pause");
		Menu(estoque);
	}
	printf("\n[1] - Cadastrar Novo Produto\n");
	printf("[2] - Menu\n");
	do
	{
		scanf("%d",&opcao);
		switch(opcao)
		{
			case 1: Cadprod(estoque);break;
			case 2: Menu(estoque);break;
			default:
			fflush(stdin);
			printf("Insira uma opcao valida\n");
		}
	}while(opcao!=1 && opcao!=2);
}

void Excluir(Produto estoque[])
{
	int codigo,i,achouprod=0,opcao;
	system("title Excluir Produto");
	system("cls");
	printf("Insira o codigo do produto a ser excluido\n");
	while(scanf("%d",&codigo)!=1)
	{
		printf("Codigo invalido, certifique-se de que inseriu o codigo corretamente\n");
		fflush(stdin);
	}
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].codigo==codigo && estoque[i].ocupado==1)
		{
			achouprod=1;
			estoque[i].ocupado=0;
			Salvar(estoque);
			printf("%s excluido com sucesso\n",estoque[i].nome);
			system("pause");
			Menu(estoque);
			break;
		}
	}
	if(achouprod==0)
	{
		printf("Nenhum produto foi encontrado\n");
		printf("[1] - Tentar Novamente\n");
		printf("[2] - Menu\n");
		scanf("%d",&opcao);
		do
		{
			scanf("%d",&opcao);
			switch(opcao)
			{
				case 1: Excluir(estoque);break;
				case 2: Menu(estoque);break;
				default:
				printf("Insira uma opcao valida\n");
				fflush(stdin);
			}
		}while(opcao!=1 && opcao!=2);
	}
}