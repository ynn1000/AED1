#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

typedef struct Node {
    Arv *a;
    struct Node *prox;
} Node;

struct fila {
    Node *frente;
    Node *final;
    int tamanho;
};

void reset(Fila *fila) {
    fila->frente = NULL;
    fila->final = NULL;
    fila->tamanho = 0;
}

Fila *create(void) {
    Fila *fila = malloc(sizeof(Fila));
    if (fila == NULL) return NULL;

    reset(fila);
    return fila;
}

int empty(Fila *fila) {
    return fila->tamanho == 0;
}

int size(Fila *fila) {
    return fila->tamanho;
}

void enqueue(Fila *fila, Arv *a) {
    Node *novo = malloc(sizeof(Node));
    if (novo == NULL) return;

    novo->a = a;
    novo->prox = NULL;

    if (empty(fila)) {
        fila->frente = novo;
    } else {
        fila->final->prox = novo;
    }

    fila->final = novo;
    fila->tamanho++;
}

Arv *dequeue(Fila *fila) {
    if (empty(fila)) return NULL;

    Node *aux = fila->frente;
    Arv *removido = aux->a;

    fila->frente = aux->prox;

    if (fila->frente == NULL)
        fila->final = NULL;

    free(aux);
    fila->tamanho--;

    return removido;
}

Arv *get(Fila *fila) {
    if (empty(fila)) return NULL;

    return fila->frente->a;
}

void clear(Fila *fila) {
    while (!empty(fila))
        dequeue(fila);
}

void fila_print(Fila *fila) {
    Node *atual = fila->frente;

    printf("[frente]\n");
    printf(" v\n");

    while (atual != NULL) {
        printf("[%p]\n", (void *) atual->a);
        atual = atual->prox;
    }

    printf(" ^\n");
    printf("[final]\n");
}
