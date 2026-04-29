#include<stdio.h>
#include<stdlib.h>
#include"cabecalho.h"

void Leitura(Produto estoque[])
{
	int i=0,j=0,k=0;
	FILE *dadosestq = fopen("estoque.txt", "r"),*dadosvendas=fopen("vendas.txt", "r");
	if(dadosestq==NULL)
	{
		dadosestq=fopen("estoque.txt","w");
		fclose(dadosestq);
		dadosestq=fopen("estoque.txt", "r");
	}
	while(i<CAPESTOQ && fscanf(dadosestq, "%44[^;];%d;%f;%d;%d\n",estoque[i].nome,&estoque[i].codigo,&estoque[i].preco,&estoque[i].quantidade,&estoque[i].ocupado)==5)
	{
		i++;
	}
	fclose(dadosestq);
	if(dadosvendas==NULL)
	{
		dadosvendas=fopen("vendas.txt","w");
		fclose(dadosvendas);
		dadosvendas=fopen("vendas.txt", "r");
	}
	while(j<CAPHIST && fscanf(dadosvendas, "%[^;];%f;%d\n",historico[j].data,&historico[j].valor,&historico[j].totalvendidos)==3)
	{
		while(k<historico[j].totalvendidos)
		{
			fscanf(dadosvendas, "%d;%44[^;];%d;%f\n",&historico[j].produtos[k].quantidade,historico[j].produtos[k].nome,&historico[j].produtos[k].codigo,&historico[j].produtos[k].ptot);
			k++;
		}
		k=0;
		j++;
	}
	totalvendas=j;
	fclose(dadosvendas);
}

void Salvar(Produto estoque[])
{
	int i;
	FILE *dadosestq=fopen("estoque.txt", "w");
	for(i=0;i<CAPESTOQ;i++)
	{
		if(estoque[i].ocupado==1)
		fprintf(dadosestq, "%s;%d;%f;%d;%d\n",estoque[i].nome,estoque[i].codigo,estoque[i].preco,estoque[i].quantidade,estoque[i].ocupado);
	}
	fclose(dadosestq);
}

void Salvarvenda()
{
	int j;
	FILE *dadosvendas=fopen("vendas.txt","a");
	if(historico[totalvendas-1].totalvendidos>0)
	{
		fprintf(dadosvendas, "%s;%f;%d\n",historico[totalvendas-1].data,historico[totalvendas-1].valor,historico[totalvendas-1].totalvendidos);
		for(j=0;j<historico[totalvendas-1].totalvendidos;j++)
		{
			fprintf(dadosvendas ,"%d;%s;%d;%f\n",historico[totalvendas-1].produtos[j].quantidade,historico[totalvendas-1].produtos[j].nome,historico[totalvendas-1].produtos[j].codigo,historico[totalvendas-1].produtos[j].ptot);
		}
		fprintf(dadosvendas,"\n");
	}
	fclose(dadosvendas);
}

void Cancelarvenda()
{
	int j;
	FILE*dadosvendas=fopen("vendas.txt","w");
	if(historico[totalvendas-2].totalvendidos>0)
	{
		fprintf(dadosvendas, "%s;%f;%d\n",historico[totalvendas-2].data,historico[totalvendas-2].valor,historico[totalvendas-2].totalvendidos);
		for(j=0;j<historico[totalvendas-2].totalvendidos;j++)
		{
			fprintf(dadosvendas ,"%d;%s;%d;%f\n",historico[totalvendas-2].produtos[j].quantidade,historico[totalvendas-2].produtos[j].nome,historico[totalvendas-2].produtos[j].codigo,historico[totalvendas-2].produtos[j].ptot);
		}
		fprintf(dadosvendas,"\n");
	}
	fclose(dadosvendas);
}
void Menu(Produto estoque[])
{
	int opcao;
	system("cls");
	system("title Menu");
	printf("======================================MENU======================================\n");
	printf("[1] - Estoque\n");
	printf("[2] - Vendas\n");
	printf("[3] - Encerrar Operacao\n");
	do
	{
		scanf("%d",&opcao);
		switch(opcao)
		{
			case 1: Estoque(estoque);break;
			case 2: Vendas(estoque);break;
			case 3: exit(0);break;
			default: 
			printf("Insira uma opcao valida\n");
			fflush(stdin);
		}	
	}while(opcao!=1 && opcao!=2 && opcao!=3);	
}

void Estoque(Produto estoque[])
{
	int opcao;
	system("cls");
	system("title Estoque");
	printf("[1] - Visualizar Estoque\n");
	printf("[2] - Buscar Produto\n");
	printf("[3] - Atualizar Estoque\n");
	printf("[4] - Cadastrar Novo Produto\n");
	printf("[5] - Excluir Produto\n");
	printf("[6] - Voltar ao Menu\n");
	do
	{
		scanf("%d",&opcao);
		switch(opcao)
		{
			case 1: Verestoque(estoque);break;
			case 2: Buscarproduto(estoque);break;
			case 3: Atestoque(estoque);break;
		    case 4: Cadprod(estoque);break;
		    case 5: Excluir(estoque);break;
			case 6: Menu(estoque);break;
			default: 
			printf("Insira uma opcao valida\n");
			fflush(stdin);
		}	
	}while(opcao!=1 && opcao!=2 && opcao!=3 && opcao!=4 && opcao!=5);	
}

void Atestoque(Produto estoque[])
{
	int opcao;
	system("title Alterar");
	system("cls");
	printf("[1] - Alterar Preco\n");
	printf("[2] - Atualizar Quantidade\n");
	printf("[3] - Alterar Nome\n");
	printf("[4] - Menu\n");
	do
	{
		scanf("%d",&opcao);
		switch(opcao)
		{
			case 1: Atp(estoque);break;
			case 2: Atq(estoque);break;
			case 3: Atn(estoque);break;
			case 4: Menu(estoque);break;
			default:
			printf("Insira uma opcao valida\n");
			fflush(stdin);
		}	
	}while(opcao!=1||opcao!=2||opcao!=3||opcao!=4||opcao!=5);
}

void Vendas(Produto estoque[])
{
	int opcao;
	system("cls");
	system("title Vendas");
	printf("[1] - Realizar Venda\n");
	printf("[2] - Relatorio de Venda\n");
	printf("[3] - Menu\n");
	do
	{
		scanf("%d",&opcao);
		switch(opcao)
		{
			case 1: Vender(estoque);break;
			case 2: Relatorio(estoque);break;
			case 3: Menu(estoque);break;
			default: 
			printf("Insira uma opcao valida\n");
			fflush(stdin);
		}
	}while(opcao!=1 && opcao!=2 && opcao!=3);
}