#include <stdio.h>
#include <stdlib.h>
#include "cabecalho.h"
Venda historico[CAPHIST];
int totalvendas=0;

int main() 
{
	Produto estoque[CAPESTOQ]= {0};
	Leitura(estoque);
	Menu(estoque);
}