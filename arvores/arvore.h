#ifndef ARVORE_H
#define ARVORE_H

typedef struct arv Arv;

Arv *inicializa(void);
Arv *cria(int c, Arv *sae, Arv *sad);
void libera(Arv *a);
void print(Arv *a);
int conta(Arv *a);
int soma(Arv *a);
int maior(Arv *a);
int altura(Arv *a);
int dois_filhos(Arv *a);
void internoefolha(Arv *a, int *no, int *folha);
int valor_por_caminho(Arv *a, int valor);
int eh_cheia(Arv *a);
int eh_pfta(Arv *a);
int completa_rec(Arv *a, int indice, int total);
int eh_completa(Arv *a);
int sao_iguais(Arv *a, Arv *b);
void soma_por_nivel(Arv *a);
int caminho(Arv *a, int alvo);
Arv *lca(Arv *a, int v1, int v2);
#endif
