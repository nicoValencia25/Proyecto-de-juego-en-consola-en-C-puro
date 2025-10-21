#include "pila.h"
#include <stdio.h>
#include "lista.h"

typedef struct nodes_t {
	void *elemento;
	void *proximo;
} nodes;

struct pila {
	nodes *tope;
	int cantidad;
};

pila_t *pila_crear()
{
	pila_t *pila = (pila_t *)lista_crear();
	if (!pila)
		return NULL;
	return pila;
}

bool pila_apilar(pila_t *pila, void *elemento)
{
	if (!pila)
		return false;
	return lista_insertar_en_posicion((lista_t *)pila, 0, elemento);
}

void *pila_desapilar(pila_t *pila)
{
	if (!pila || !pila->tope)
		return NULL;
	return lista_sacar_de_posicion((lista_t *)pila, 0);
}

bool pila_vacia(pila_t *pila)
{
	return (!pila || !pila->tope);
}

size_t pila_tamanio(pila_t *pila)
{
	return lista_tamanio((lista_t *)pila);
}

void *pila_tope(pila_t *pila)
{
	if (!pila || !pila->tope)
		return NULL;
	return pila->tope->elemento;
}

void pila_destruir(pila_t *pila)
{
	if (!pila)
		return;
	lista_destruir((lista_t *)pila);
}

//
// Created by nicov on 4/13/25.
//
