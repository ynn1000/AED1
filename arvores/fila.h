#ifndef FILA_H
#define FILA_H

typedef struct fila Fila;
typedef struct arv Arv;

void reset(Fila *fila);
Fila *create(void);
int empty(Fila *fila);
int size(Fila *fila);
void enqueue(Fila *fila, Arv *a);
Arv* dequeue(Fila *fila);
void front(Fila *fila);
Arv* get(Fila *fila);
void clear(Fila *fila);
void fila_print(Fila *fila);

#endif
