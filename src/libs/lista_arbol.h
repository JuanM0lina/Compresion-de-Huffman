#ifndef __Lista_H
#define __Lista_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct elemento elemento;

typedef struct Nodo {
	elemento *e;
	struct Nodo *siguiente;
	struct Nodo *anterior;
	struct Nodo *rama_izq;
	struct Nodo *rama_der;
} Nodo;

typedef Nodo* direccion;

typedef struct Lista {
	int tam;
	direccion frente;
	direccion final;
    size_t tam_elemento;
} Lista;

// Operaciones de construcción
void initialize(Lista *l, size_t tam_elemento);
void destroy(Lista *l);
void destroy_arbol(Nodo *raiz);

// Operaciones de modificación
void add(Lista *l, elemento *e);
direccion dequeue(Lista *l);

int size(Lista *l);

#endif