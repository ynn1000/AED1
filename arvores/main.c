#include <stdio.h>
#include "arvore.h"

struct arv {
    int c;
    struct arv *esq;
    struct arv *dir;
};

int main(){
	Arv *a1 = cria(100, inicializa(), inicializa());
	Arv *a2 = cria(98, inicializa(), a1);
	Arv *a3 = cria(101, inicializa(), inicializa());
	Arv *a4 = cria(102, inicializa(), inicializa());
	Arv *a5 = cria(99, a3, a4);
	Arv *a6 = cria(97, a2, a5);

	Arv *b1 = cria(100, inicializa(), inicializa());
	Arv *b2 = cria(98, inicializa(), b1);
	Arv *b3 = cria(101, inicializa(), inicializa());
	Arv *b4 = cria(102, inicializa(), inicializa());
	Arv *b5 = cria(99, b3, b4);
	Arv *b6 = cria(97, b2, b5);

	Arv *c1 = cria(15, inicializa(), inicializa());
	Arv *c2 = cria(12, inicializa(), c1);
	Arv *c3 = cria(30, inicializa(), inicializa());
	Arv *c4 = cria(25, c2, c3);
	Arv *c5 = cria(40, inicializa(), inicializa());
	Arv *c6 = cria(35, c4, c5);
	Arv *c7 = cria(20, inicializa(), c6);

	print(a6);
	printf("\n");
	printf("numero de elementos na arvere: %d\n", conta(a6));
	printf("soma dos elementos: %d\n", soma(a6));
	printf("maior elemento: %d\n", maior(a6));
	printf("altura da arvere: %d\n", altura(a6));
	printf("numero de pais com dois filhos: %d\n", dois_filhos(a6));

	int no = 0, folha = 0;
	internoefolha(a6, &no, &folha);
	printf("nos internos: %d | folhas: %d\n", no, folha);

	int caminho_valor = valor_por_caminho(a6, 295);
	if(caminho_valor == 1) printf("há um caminho cuja a soma é 295\n");
	else printf("não há um caminho cuja a soma seja 295\n");

	int cheia = eh_cheia(a6);
	if(cheia == 1) printf("arvore cheia.\n");
	else printf("arvore nao cheia.\n");

	int pfta = eh_pfta(a6);
	if(pfta == 1) printf("arvore perfeita.\n");
	else printf("imperfeita.\n");
	
	int completa = eh_completa(a6);
	if(completa == 1) printf("é completa\n");
	else printf("não é completa\n");

	int igual = sao_iguais(a6, b6);
	if(igual == 1) printf("sao iguais.\n");
	else printf("nao sao iguais\n");

	int igual2 = sao_iguais(a6, c6);
	if(igual2 == 1) printf("sao iguais.\n");
        else printf("nao sao iguais\n");
	
	soma_por_nivel(a6);
	
	caminho(a6, 100);
	
	printf("\n");
	Arv *ancestral = lca(a6, 100, 102);
	printf("%d", ancestral->c);
	libera(a6);
	return 0;
}
