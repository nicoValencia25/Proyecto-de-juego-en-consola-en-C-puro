#include "lista.h"
#include <stdio.h>

typedef struct nodes_t {
	void *elemento;
	void *proximo;
} nodes;

struct lista {
	nodes *primer_elemento;
	nodes *ultimo_elemento;
	int cantidad;
};

struct lista_iterador {
	nodes *actual;
};

lista_t *lista_crear()
{
	lista_t *lista = malloc(sizeof(lista_t));
	if (lista == NULL) {
		return NULL;
	}
	lista->primer_elemento = NULL;
	lista->ultimo_elemento = NULL;
	lista->cantidad = 0;
	return lista;
}

bool lista_insertar(lista_t *lista, void *elemento)
{
	if (!lista)
		return false;

	if (lista->primer_elemento == NULL) {
		nodes *nodo = malloc(sizeof(nodes));
		if (!nodo)
			return false;

		nodo->elemento = elemento;
		nodo->proximo = NULL;
		lista->primer_elemento = nodo;
		lista->cantidad++;
		lista->ultimo_elemento = nodo;
		return true;
	} else {
		nodes *nodo = malloc(sizeof(nodes));
		if (!nodo)
			return false;

		nodo->elemento = elemento;
		nodo->proximo = NULL;
		lista->ultimo_elemento->proximo = nodo;
		lista->ultimo_elemento = nodo;
		lista->cantidad++;

		return true;
	}
}

bool lista_insertar_en_posicion(lista_t *lista, int posicion, void *elemento)
{
	if (!lista)
		return false;

	if (posicion < 0 || posicion > lista->cantidad)
		return false;

	nodes *nodo = malloc(sizeof(nodes));
	if (!nodo)
		return false;
	nodo->elemento = elemento;
	nodo->proximo = NULL;
	if (posicion == 0) {
		nodo->proximo = lista->primer_elemento;
		lista->primer_elemento = nodo;
		if (lista->cantidad == 0)
			lista->ultimo_elemento = nodo;
	} else if (posicion == lista->cantidad) {
		lista->ultimo_elemento->proximo = nodo;
		lista->ultimo_elemento = nodo;
	} else {
		nodes *actual = lista->primer_elemento;
		for (int i = 1; i < posicion; i++) {
			actual = actual->proximo;
		}
		nodo->proximo = actual->proximo;
		actual->proximo = nodo;
	}
	lista->cantidad++;
	return true;
}

size_t lista_tamanio(lista_t *lista)
{
	if (!lista)
		return 0;
	return (size_t)lista->cantidad;
}

void *lista_obtener_elemento(lista_t *lista, int posicion)
{
	if (!lista)
		return NULL;
	if (lista->cantidad == 0)
		return NULL;
	if (posicion < 0 || posicion > lista->cantidad)
		return NULL;
	nodes *actual = lista->primer_elemento;

	for (int i = 1; i <= posicion; i++) {
		actual = actual->proximo;
	}
	return actual->elemento;
}

void *lista_sacar_de_posicion(lista_t *lista, int posicion)
{
	if (!lista)
		return NULL;
	if (lista->cantidad == 0)
		return NULL;
	if (posicion < 0 || posicion > lista->cantidad)
		return NULL;
	nodes *nodo_a_sacar = NULL;
	void *dato;

	if (posicion == 0) {
		nodo_a_sacar = lista->primer_elemento;
		lista->primer_elemento = nodo_a_sacar->proximo;
		if (lista->primer_elemento == NULL)
			lista->ultimo_elemento = NULL;
	} else {
		nodes *anterior = lista->primer_elemento;
		for (int i = 1; i < posicion; i++) {
			anterior = anterior->proximo;
		}
		nodo_a_sacar = anterior->proximo;
		anterior->proximo = nodo_a_sacar->proximo;
		if (anterior->proximo == NULL)
			lista->ultimo_elemento = anterior;
	}
	dato = nodo_a_sacar->elemento;
	free(nodo_a_sacar);
	lista->cantidad--;
	return dato;
}

void *lista_sacar_elemento(lista_t *lista, void *elemento)
{
	if (!lista || lista->cantidad == 0)
		return NULL;
	nodes *actual = lista->primer_elemento;
	nodes *anterior = NULL;

	while (actual != NULL) {
		if (actual->elemento == elemento) {
			if (anterior == NULL) {
				lista->primer_elemento = actual->proximo;
				if (lista->primer_elemento == NULL)
					lista->ultimo_elemento = NULL;
			} else {
				anterior->proximo = actual->proximo;
				if (anterior->proximo == NULL)
					lista->ultimo_elemento = anterior;
			}
			void *dato = actual->elemento;
			free(actual);
			lista->cantidad--;
			return dato;
		}
		anterior = actual;
		actual = actual->proximo;
	}
	return NULL;
}

int lista_buscar_posicion(lista_t *lista, void *elemento)
{
	if (!lista || lista->cantidad == 0)
		return -1;
	nodes *actual = lista->primer_elemento;
	int posicion = 0;
	while (actual != NULL) {
		if (actual->elemento == elemento)
			return posicion;
		actual = actual->proximo;
		posicion++;
	}
	return -1;
}

void *lista_buscar(lista_t *lista, bool (*criterio)(void *, void *),
		   void *contexto)
{
	if (!lista)
		return NULL;
	nodes *actual = lista->primer_elemento;
	while (actual != NULL) {
		if (criterio(actual->elemento, contexto))
			return actual->elemento;
		actual = actual->proximo;
	}
	return NULL;
}

int lista_iterar(lista_t *lista, bool (*f)(void *, void *), void *contexto)
{
	if (!lista || !f)
		return 0;
	int iteraciones = 0;
	nodes *actual = lista->primer_elemento;
	while (actual != NULL) {
		if (!f(actual->elemento, contexto)) {
			iteraciones++;
			return iteraciones;
		}
		actual = actual->proximo;
		iteraciones++;
	}
	return iteraciones;
}

void lista_destruir(lista_t *lista)
{
	if (!lista)
		return;
	nodes *actual = lista->primer_elemento;
	while (actual != NULL) {
		nodes *proximo = actual->proximo;
		free(actual);
		actual = proximo;
	}
	free(lista);
}

lista_iterador_t *lista_iterador_crear(lista_t *lista)
{
	if (!lista)
		return NULL;
	lista_iterador_t *iterador = malloc(sizeof(lista_iterador_t));
	if (!iterador)
		return NULL;
	iterador->actual = lista->primer_elemento;
	return iterador;
}

bool lista_iterador_quedan_elementos_por_recorrer(lista_iterador_t *iterador)
{
	return (iterador != NULL && iterador->actual != NULL);
}

void lista_iterador_proxima_iteracion(lista_iterador_t *iterador)
{
	if (!iterador || !iterador->actual)
		return;
	iterador->actual = iterador->actual->proximo;
}

void *lista_iterador_obtener_elemento(lista_iterador_t *iterador)
{
	if (!iterador || !iterador->actual)
		return NULL;
	return iterador->actual->elemento;
}

void lista_iterador_destruir(lista_iterador_t *iterador)
{
	free(iterador);
}
