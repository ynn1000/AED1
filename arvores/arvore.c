#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"
#include "fila.h"

struct arv {
	int c;
	struct arv *esq;
	struct arv *dir;
};

Arv *inicializa(void){
	return NULL;
}

Arv *cria(int c, Arv *sae, Arv *sad){
	Arv *p = malloc(sizeof(Arv));
	if(p == NULL) return NULL;

	p->c = c;
	p->esq = sae;
	p->dir = sad;

	return p;
}

void libera(Arv *a){
	if(a == NULL) return;

	libera(a->esq);
	libera(a->dir);
	free(a);
}

void print(Arv *a){
	if(a == NULL) return;

	print(a->esq);
	printf("%d ", a->c);
	print(a->dir);
}

int conta(Arv *a){
	if(a == NULL) return 0;
	
	return 1 + conta(a->esq) + conta(a->dir);
}


int soma(Arv *a){
	if(a == NULL) return 0;

	return a->c + soma(a->esq) + soma(a->dir);
}

int maior(Arv *a){
	if(a == NULL) return 0;
	
	int esq = maior(a->esq);
	int dir = maior(a->dir);

	int m = a->c;

	if(esq > m) m = esq;
	if(dir > m) m = dir;
	
	return m;
}

int altura(Arv *a){
	if(a == NULL) return -1;
	if(a->esq == NULL && a->dir == NULL) return 0;

	int esq = altura(a->esq);
	int dir = altura(a->dir);

	if(esq > dir) return 1 + esq;
	return 1 + dir;
}

int dois_filhos(Arv *a){
	if(a == NULL) return 0;

	if(a->esq != NULL && a->dir != NULL) return 1 + dois_filhos(a->esq) + dois_filhos(a->dir);

	dois_filhos(a->esq);
	dois_filhos(a->dir);
}

void internoefolha(Arv *a, int *no, int *folha){
	if(a == NULL) return;

	if(a->esq != NULL || a->dir != NULL) (*no)++; 
	else (*folha)++;

	internoefolha(a->esq, no, folha);
	internoefolha(a->dir, no, folha);
}

int valor_por_caminho(Arv *a, int valor){
	if(a == NULL) return 0;
	if(a->esq == NULL && a->dir == NULL){
		return valor == a->c;
	}

	return valor_por_caminho(a->esq, valor - a->c) || valor_por_caminho(a->dir, valor - a->c);
}

int eh_cheia(Arv *a){
	if(a == NULL) return 1;

	if((a->esq != NULL && a->dir != NULL) || (a->esq == NULL && a->dir == NULL)){
		return eh_cheia(a->esq) && eh_cheia(a->dir);
	} 

	return 0;
}

int eh_pfta(Arv *a){
	if(a == NULL) return 1;

	if(((a->esq != NULL && a->dir != NULL) || (a->esq == NULL && a->dir == NULL)) && altura(a->esq) == altura(a->dir)){
		return eh_pfta(a->esq) && eh_pfta(a->dir);
	}
	
	return 0;
}

int completa_rec(Arv *a, int indice, int total) {
    if (a == NULL) return 1;

    if (indice > total) return 0;

    return completa_rec(a->esq, 2 * indice, total) &&
           completa_rec(a->dir, 2 * indice + 1, total);
}

int eh_completa(Arv *a) {
    int total = conta(a);
    return completa_rec(a, 1, total);
}

int sao_iguais(Arv *a, Arv *b){
	if(a == NULL && b == NULL) return 1;
	if((a == NULL && b != NULL) || (a != NULL && b == NULL)) return 0;

	if(a->c == b->c){
		return sao_iguais(a->esq, b->esq) && sao_iguais(a->dir, b->dir);
	}

	return 0;
}

void soma_por_nivel(Arv *a) {
    if (a == NULL) return;

    Fila *f = create();
    enqueue(f, a);

    int nivel = 0;

    while (!empty(f)) {
        int quantidade = size(f);
        int soma = 0;

        for (int i = 0; i < quantidade; i++) {
            Arv *atual = dequeue(f);

            soma += atual->c;

            if (atual->esq)
                enqueue(f, atual->esq);

            if (atual->dir)
                enqueue(f, atual->dir);
        }

        printf("nivel %d: %d\n", nivel, soma);
        nivel++;
    }

    free(f);
}

int caminho(Arv *a, int alvo) {
    if (a == NULL) return 0;

    if (a->c == alvo) {
        printf("%d", a->c);
        return 1;
    }

    if (caminho(a->esq, alvo)) {
        printf(" <- %d", a->c);
        return 1;
    }

    if (caminho(a->dir, alvo)) {
        printf(" <- %d", a->c);
        return 1;
    }

    return 0;
}

Arv *lca(Arv *a, int v1, int v2) {
    if (a == NULL) return NULL;

    if (a->c == v1 || a->c == v2)
        return a;

    Arv *esq = lca(a->esq, v1, v2);
    Arv *dir = lca(a->dir, v1, v2);

    if (esq != NULL && dir != NULL)
        return a;

    if (esq != NULL)
        return esq;

    return dir;
}
