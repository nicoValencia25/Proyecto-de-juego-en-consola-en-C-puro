#include "cola.h"
#include <stdio.h>
#include "lista.h"

typedef struct nodes_t {
	void *elemento;
	void *proximo;
} nodes;

struct cola {
	nodes *frente;
	nodes *final;
	int cantidad;
};

cola_t *cola_crear()
{
	cola_t *cola = (cola_t *)lista_crear();
	if (!cola)
		return NULL;
	return cola;
}

bool cola_encolar(cola_t *cola, void *elemento)
{
	if (!cola)
		return false;
	return lista_insertar((lista_t *)cola, elemento);
}

void *cola_desencolar(cola_t *cola)
{
	if (!cola || !cola->frente)
		return NULL;
	int pos = 0;
	return lista_sacar_de_posicion((lista_t *)cola, pos);
}

bool cola_vacia(cola_t *cola)
{
	return (cola == NULL || cola->cantidad == 0);
}

size_t cola_tamanio(cola_t *cola)
{
	return lista_tamanio((lista_t *)cola);
}

void *cola_frente(cola_t *cola)
{
	if (!cola || !cola->frente)
		return NULL;
	return cola->frente->elemento;
}

void cola_destruir(cola_t *cola)
{
	if (!cola)
		return;
	lista_destruir((lista_t *)cola);
}
