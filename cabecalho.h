#define CAPESTOQ 50
#define CAPVENDA 50
#define CAPHIST 50

typedef struct 
{
	char nome[45];
	int codigo,quantidade,ocupado;
	float preco;
}Produto;

typedef struct 
{	
	int quantidade,codigo;
	char nome[45];
	float ptot;
}Prodvenda;

typedef struct 
{
	Prodvenda produtos[CAPVENDA];
	float valor;
	char data[20];
	int totalvendidos;
}Venda;

extern Venda historico[CAPHIST];
extern int totalvendas;

void Menu();
void Estoque(Produto estoque[]);
void Verestoque(Produto estoque[]);
void Atestoque(Produto estoque[]);
void Atp(Produto estoque[]);
void Atq(Produto estoque[]);
void Vender(Produto estoque[]);
void Cadprod(Produto estoque[]);
void Excluir(Produto estoque[]);
void Vendas(Produto estoque[]);
void Buscarproduto(Produto estoque[]);
void Salvar(Produto estoque[]);
void Atn(Produto estoque[]);
void Salvarvenda();
void Relatorio(Produto estoque[]);
void Cancelarvenda();
void Leitura(Produto estoque[]);