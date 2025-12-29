#include "lista_arbol.h"

void initialize (Lista *l, size_t tam_elemento) {
    l->tam = 0;
    l->frente = NULL;
    l->final = NULL;
    l->tam_elemento = tam_elemento;
}

void destroy(Lista *l) {
    while (l->tam > 0) {
        direccion n = dequeue(l);
        free(n->e);
        free(n);
    }
    l->frente = NULL;
    l->final = NULL;
    l->tam_elemento = 0;
}

void destroy_arbol(Nodo *raiz) {
    if (raiz == NULL)
        return;

    destroy_arbol(raiz->rama_izq);
    destroy_arbol(raiz->rama_der);

    free(raiz->e);
    free(raiz);
}

void add(Lista *l, elemento *e) {
    Nodo *aux = malloc(sizeof(Nodo));
    aux->e = malloc(l->tam_elemento);

    memcpy(aux->e, e, l->tam_elemento);

    aux->siguiente = NULL;
    aux->anterior = l->final;
    aux->rama_izq = NULL;
	aux->rama_der = NULL;

    if(l->tam == 0)
        l->frente = aux;
    else {
        l->final->siguiente = aux;
    }
    l->final = aux;
    l->tam++;
}

direccion dequeue(Lista *l) {
    if(l->tam == 0) {
        printf("Error. lista. dequeue(). Lista vac%ca", 161);
        exit(1);
    }

    direccion aux = l->frente;
    l->frente = aux->siguiente;
    if(l->frente == NULL)
        l->final = NULL;
    else
        l->frente->anterior = NULL;
    l->tam--;
    
    aux->siguiente = NULL;
    aux->anterior = NULL;
    return aux;
}

int size(Lista *l) {
    return l->tam;
}