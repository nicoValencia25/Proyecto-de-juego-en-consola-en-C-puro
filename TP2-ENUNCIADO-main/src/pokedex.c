#include "pokedex.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

struct pokedex {
	unsigned id;
	const char *nombre;
	tipo_pokemon tipo;
	unsigned fuerza;
	unsigned destreza;
	unsigned inteligencia;
	int cantidad;
	struct pokemon *poke;
	bool busqueda;
};

unsigned funcion_id(char *string, size_t indice, size_t tamanio)
{
	unsigned id_aux;
	string[indice] = '\0';
	id_aux = (unsigned)atoi(string);
	memset(string, 0, tamanio);
	return id_aux;
}

const char *funcion_nombre(char *string, size_t indice, size_t tamanio)
{
	string[indice] = '\0';
	const char *nombre_aux = malloc((size_t)tamanio * sizeof(char));
	if (nombre_aux == NULL) {
		return NULL;
	}
	strcpy((char *)nombre_aux, (const char *)string);
	memset(string, 0, tamanio);
	return nombre_aux;
}

tipo_pokemon funcion_tipo(char *string, size_t indice, size_t tamanio)
{
	tipo_pokemon tipo_aux = TIPO_NORMAL;
	string[indice] = '\0';
	if (string[0] == 'A') {
		tipo_aux = TIPO_AGUA;
	} else if (string[0] == 'F') {
		tipo_aux = TIPO_FUEGO;
	} else if (string[0] == 'P') {
		tipo_aux = TIPO_PLANTA;
	} else if (string[0] == 'R') {
		tipo_aux = TIPO_ROCA;
	} else if (string[0] == 'E') {
		tipo_aux = TIPO_ELECTRICO;
	} else if (string[0] == 'N') {
		tipo_aux = TIPO_NORMAL;
	} else if (string[0] == 'L') {
		tipo_aux = TIPO_LUCHA;
	}
	memset(string, 0, tamanio);
	return tipo_aux;
}

bool funcion_tipo_valido(char *string)
{
	if (string[0] == 'A')
		return true;
	if (string[0] == 'F')
		return true;
	if (string[0] == 'P')
		return true;
	if (string[0] == 'R')
		return true;
	if (string[0] == 'E')
		return true;
	if (string[0] == 'N')
		return true;
	if (string[0] == 'L')
		return true;

	return false;
}
unsigned funcion_fuerza_destreza_inteligencia(char *string, size_t indice,
					      size_t tamanio)
{
	unsigned item_aux;
	string[indice] = '\0';
	item_aux = (unsigned)atoi(string);
	memset(string, 0, tamanio);
	return item_aux;
}

pokedex_t *funcion_agregar_pokemon(pokedex_t *pokedex, int cantidad_pokedex,
				   size_t tamanio, unsigned id_aux,
				   const char *nombre_aux,
				   tipo_pokemon tipo_aux, unsigned fuerza_aux,
				   unsigned destreza_aux,
				   unsigned inteligencia_aux)
{
	pokedex[cantidad_pokedex - 1].id = id_aux;
	pokedex[cantidad_pokedex - 1].nombre =
		realloc((void *)nombre_aux, (size_t)tamanio * sizeof(char));
	pokedex[cantidad_pokedex - 1].tipo = tipo_aux;
	pokedex[cantidad_pokedex - 1].fuerza = fuerza_aux;
	pokedex[cantidad_pokedex - 1].destreza = destreza_aux;
	pokedex[cantidad_pokedex - 1].inteligencia = inteligencia_aux;
	pokedex[cantidad_pokedex - 1].poke = NULL;
	pokedex->cantidad = cantidad_pokedex;
	return pokedex;
}
char *funcion_agregar_espacio_string(char *string, size_t tamanio)
{
	tamanio = tamanio > 0 ? tamanio * 2 : 16;
	char *nuevo_buffer =
		(char *)realloc((void *)string, (size_t)tamanio * sizeof(char));
	if (nuevo_buffer == NULL) {
		free(string);
		return NULL;
	}
	string = nuevo_buffer;
	return string;
}
pokedex_t *funcion_agregar_pokedex(pokedex_t *pokedex, int cantidad_pokedex)
{
	cantidad_pokedex++;
	pokedex_t *nueva_poke = (pokedex_t *)realloc(
		pokedex, (size_t)cantidad_pokedex * sizeof(pokedex_t));
	if (nueva_poke == NULL) {
		free(pokedex);
		return NULL;
	}
	pokedex = nueva_poke;
	return pokedex;
}

pokedex_t *pokedex_abrir(const char *archivo)
{
	if (archivo == NULL) {
		return NULL;
	}
	FILE *csv;
	csv = fopen(archivo, "r");
	if (csv == NULL) {
		return NULL;
	}
	size_t tamanio = 16;
	char *string = (char *)calloc((size_t)tamanio, sizeof(char));
	if (string == NULL) {
		return NULL;
	}
	string[0] = '\0';

	int cantidad_pokedex = 1;
	pokedex_t *pokedex = (pokedex_t *)calloc((size_t)cantidad_pokedex,
						 sizeof(pokedex_t));
	if (pokedex == NULL) {
		return NULL;
	}
	int caracter;
	int posicion = 0;
	size_t indice = 0;
	unsigned id_aux = 0;
	const char *nombre_aux = NULL;
	tipo_pokemon tipo_aux = TIPO_NORMAL;
	unsigned fuerza_aux = 0;
	unsigned destreza_aux = 0;
	unsigned inteligencia_aux = 0;
	int cantidad_aux = 0;

	bool primer_poke_invalido = true;

	while ((caracter = fgetc(csv)) != EOF) {
		if ((char)caracter == ';') {
			if (posicion == 0) {
				id_aux = funcion_id(string, indice,
						    (size_t)tamanio);
				indice = 0;
				posicion = 1;
			} else if (posicion == 1) {
				nombre_aux = funcion_nombre(string, indice,
							    (size_t)tamanio);
				indice = 0;
				posicion = 2;
			} else if (posicion == 2) {
				if (funcion_tipo_valido(string)) {
					tipo_aux =
						funcion_tipo(string, indice,
							     (size_t)tamanio);
					indice = 0;
					posicion = 3;
				} else {
					if ((nombre_aux) != NULL) {
						free((void *)nombre_aux);
					}
					free(string);
					fclose(csv);
					if (primer_poke_invalido) {
						free(pokedex);
						return NULL;
					}
					return pokedex;
				}
			} else if (posicion == 3) {
				fuerza_aux =
					funcion_fuerza_destreza_inteligencia(
						string, indice,
						(size_t)tamanio);
				indice = 0;
				posicion = 4;
			} else if (posicion == 4) {
				destreza_aux =
					funcion_fuerza_destreza_inteligencia(
						string, indice,
						(size_t)tamanio);
				indice = 0;
				posicion = 5;
			}
		}
		if ((caracter == '\n' && posicion != 5) ||
		    (char)caracter == ' ') {
			if ((nombre_aux) != NULL) {
				free((void *)nombre_aux);
			}
			free(string);
			fclose(csv);
			if (primer_poke_invalido) {
				free(pokedex);
				return NULL;
			}
			return pokedex;
		}
		if (caracter == '\n' && posicion == 5) {
			inteligencia_aux = funcion_fuerza_destreza_inteligencia(
				string, indice, (size_t)tamanio);
			indice = 0;
			posicion = 0;
			cantidad_aux++;
			if (cantidad_aux > cantidad_pokedex) {
				pokedex = funcion_agregar_pokedex(
					pokedex, cantidad_pokedex);
				if (pokedex == NULL) {
					free(pokedex);
					return NULL;
				}
				cantidad_pokedex++;
			}
			pokedex = funcion_agregar_pokemon(
				pokedex, cantidad_pokedex, (size_t)tamanio,
				id_aux, nombre_aux, tipo_aux, fuerza_aux,
				destreza_aux, inteligencia_aux);
			nombre_aux = NULL;
			primer_poke_invalido = false;
		}
		if (indice >= (size_t)tamanio - 1) {
			string =
				funcion_agregar_espacio_string(string, tamanio);
			tamanio = tamanio * 2;
		}
		if ((char)caracter != ';') {
			string[indice] = (char)caracter;
			indice++;
		}
	}
	if (caracter == EOF && posicion == 5) {
		inteligencia_aux = funcion_fuerza_destreza_inteligencia(
			string, indice, (size_t)tamanio);
		cantidad_aux++;
		if (cantidad_aux > cantidad_pokedex) {
			pokedex = funcion_agregar_pokedex(pokedex,
							  cantidad_pokedex);
			if (pokedex == NULL) {
				free(pokedex);
				return NULL;
			}
			cantidad_pokedex++;
		}
		pokedex = funcion_agregar_pokemon(pokedex, cantidad_pokedex,
						  (size_t)tamanio, id_aux,
						  nombre_aux, tipo_aux,
						  fuerza_aux, destreza_aux,
						  inteligencia_aux);
		nombre_aux = NULL;
		primer_poke_invalido = false;
	}
	if ((nombre_aux) != NULL) {
		free((void *)nombre_aux);
	}
	free(string);
	fclose(csv);
	if (primer_poke_invalido) {
		free(pokedex);
		return NULL;
	}
	return pokedex;
}

unsigned pokedex_cantidad_pokemones(pokedex_t *pokedex)
{
	if (pokedex == NULL) {
		return 0;
	}
	return (unsigned)pokedex->cantidad;
}

const char *mi_strdup(const char *s)
{
	const char *copia = malloc(strlen(s) + 1);
	if (copia == NULL) {
		return NULL;
	}
	memcpy((void *)copia, (const void *)s, strlen(s) + 1);
	return copia;
}

const struct pokemon *pokedex_buscar_pokemon_nombre(pokedex_t *pokedex,
						    const char *nombre)
{
	if (!pokedex || !nombre) {
		return NULL;
	}
	int i;
	int n = (pokedex->cantidad);

	struct pokemon *poke_aux = malloc(sizeof(struct pokemon));
	if (poke_aux == NULL) {
		return NULL;
	}

	for (i = 0; i < n; i++) {
		if (strcmp(pokedex[i].nombre, nombre) == 0) {
			poke_aux->id = pokedex[i].id;
			poke_aux->nombre = mi_strdup(pokedex[i].nombre);
			poke_aux->tipo = pokedex[i].tipo;
			poke_aux->fuerza = pokedex[i].fuerza;
			poke_aux->destreza = pokedex[i].destreza;
			poke_aux->inteligencia = pokedex[i].inteligencia;

			pokedex[i].poke =
				realloc(poke_aux, sizeof(struct pokemon));
			if (pokedex[i].poke == NULL) {
				return NULL;
			}

			pokedex->busqueda = true;

			return pokedex[i].poke;
		}
	}
	free(poke_aux);
	return NULL;
}

const struct pokemon *pokedex_buscar_pokemon_id(pokedex_t *pokedex, unsigned id)
{
	if (!pokedex || !id) {
		return NULL;
	}
	int i;
	int n = (pokedex->cantidad);

	struct pokemon *poke_aux = malloc(sizeof(struct pokemon));
	if (poke_aux == NULL) {
		return NULL;
	}

	for (i = 0; i < n; i++) {
		if (pokedex[i].id == id) {
			poke_aux->id = pokedex[i].id;
			poke_aux->nombre = mi_strdup(pokedex[i].nombre);
			poke_aux->tipo = pokedex[i].tipo;
			poke_aux->fuerza = pokedex[i].fuerza;
			poke_aux->destreza = pokedex[i].destreza;
			poke_aux->inteligencia = pokedex[i].inteligencia;

			pokedex[i].poke =
				realloc(poke_aux, sizeof(struct pokemon));
			if (pokedex[i].poke == NULL) {
				return NULL;
			}
			pokedex->busqueda = true;

			return pokedex[i].poke;
		}
	}
	free(poke_aux);
	return NULL;
}

void ordenar_por_id(pokedex_t *pokedex, int cantidad)
{
	if (pokedex == NULL || cantidad < 2)
		return;
	bool guardar = pokedex->busqueda;

	for (int i = 0; i < cantidad - 1; i++) {
		for (int j = 0; j < cantidad - i - 1; j++) {
			if (pokedex[j].id > pokedex[j + 1].id) {
				pokedex_t temp = pokedex[j];
				const char *temp_c = pokedex[j].nombre;
				pokedex[j] = pokedex[j + 1];
				pokedex[j].nombre = pokedex[j + 1].nombre;
				pokedex[j + 1] = temp;
				pokedex[j + 1].nombre = temp_c;
			}
		}
	}
	pokedex->cantidad = cantidad;
	pokedex->busqueda = guardar;
}
void ordenar_por_nombre(pokedex_t *pokedex, int cantidad)
{
	if (pokedex == NULL || cantidad < 2)
		return;
	bool guardar = pokedex->busqueda;

	for (int i = 0; i < cantidad - 1; i++) {
		for (int j = 0; j < cantidad - i - 1; j++) {
			if (strcmp(pokedex[j].nombre, pokedex[j + 1].nombre) >
			    0) {
				pokedex_t temp = pokedex[j];
				const char *temp_c = pokedex[j].nombre;
				pokedex[j] = pokedex[j + 1];
				pokedex[j].nombre = pokedex[j + 1].nombre;
				pokedex[j + 1] = temp;
				pokedex[j + 1].nombre = temp_c;
			}
		}
	}
	pokedex->cantidad = cantidad;
	pokedex->busqueda = guardar;
}

unsigned pokedex_iterar_pokemones(pokedex_t *pokedex, enum modo_iteracion modo,
				  bool (*funcion)(struct pokemon *, void *),
				  void *ctx)
{
	if (pokedex == NULL || funcion == NULL) {
		return 0;
	}
	unsigned iterados = 0;
	int i;
	struct pokemon *poke_aux;
	int n = pokedex->cantidad;
	if (modo == ITERAR_NOMBRE) {
		ordenar_por_nombre(pokedex, pokedex->cantidad);
	}
	if (modo == ITERAR_ID) {
		ordenar_por_id(pokedex, pokedex->cantidad);
	}
	for (i = 0; i < (n); i++) {
		poke_aux = malloc(sizeof(struct pokemon));
		if (poke_aux == NULL) {
			return 0;
		}
		poke_aux->id = pokedex[i].id;
		poke_aux->nombre = mi_strdup(pokedex[i].nombre);
		poke_aux->tipo = pokedex[i].tipo;
		poke_aux->fuerza = pokedex[i].fuerza;
		poke_aux->destreza = pokedex[i].destreza;
		poke_aux->inteligencia = pokedex[i].inteligencia;

		pokedex[i].poke = realloc(poke_aux, sizeof(struct pokemon));
		if (pokedex[i].poke == NULL) {
			return 0;
		}
		if (!funcion(pokedex[i].poke, ctx)) {
			iterados++;
			pokedex->busqueda = true;
			return iterados;
		}
		iterados++;
	}
	pokedex->busqueda = true;
	return iterados;
}

void pokedex_destruir(pokedex_t *pokedex)
{
	if (pokedex != NULL) {
		int n = (pokedex->cantidad);
		if (pokedex->busqueda) {
			for (int i = 0; i < n; i++) {
				free((void *)pokedex[i].nombre);
				if (pokedex[i].poke != NULL) {
					if (pokedex[i].poke->nombre != NULL) {
						free((void *)pokedex[i]
							     .poke->nombre);
					}
					free(pokedex[i].poke);
				}
			}
		}
		if (!pokedex->busqueda) {
			for (int i = 0; i < n; i++) {
				free((void *)pokedex[i].nombre);
			}
		}

		free(pokedex);
	}
}