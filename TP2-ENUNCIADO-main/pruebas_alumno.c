#include "pa2m.h"
#include "tp2.h"

typedef struct {
	int key;
	char *label;
	MenuAction action;
	void *ctx;
} MenuItem;

struct menu {
	MenuItem *items;
	size_t size, cap;
};

//Codigo de tp2 a testear

unsigned *crear_vector(unsigned numero)
{
	unsigned seed = numero;
	unsigned *vec = calloc(200, sizeof(unsigned));
	if (vec == NULL)
		return 0;
	vec[9] = 0;
	for (unsigned i = 0; i < 10; i++) {
		vec[i] = seed % 10;
		if (vec[i] == 0) {
			vec[i] += 1;
		}
		seed /= 10;
	}
	if (vec[9] == 0)
		vec[9] += 2;
	return vec;
}

void crear_cola_spawn(cola_t *cola, lista_t *lista, unsigned numero)
{
	unsigned *vec = crear_vector(numero);
	size_t i = 0;
	size_t s_list = lista_tamanio(lista);
	size_t j = 0;
	for (i = 0; i < s_list; i++) {
		struct poke_spawn *pokemon =
			calloc(1, sizeof(struct poke_spawn));
		if (pokemon == NULL)
			return;
		struct pokemon *poke = lista_obtener_elemento(lista, (int)i);
		pokemon->prop = poke;
		if (vec[j] == 0) {
			free(vec);
			j = 0;
			vec = crear_vector(numero);
		}
		if (vec[j + 1] == 0) {
			free(vec);
			j = 0;
			vec = crear_vector(numero);
		}
		pokemon->pos_x = vec[j];
		pokemon->pos_y = vec[j + 1];
		cola_encolar(cola, pokemon);
		j++;
	}
	free(vec);
}

void destruir_cola_spawn(cola_t *cola)
{
	struct poke_spawn *elem = cola_desencolar(cola);
	while (elem != NULL) {
		free(elem);
		elem = cola_desencolar(cola);
	}
}

bool alistar_pokemons(struct pokemon *pokemon, void *ctx)
{
	if (lista_insertar(ctx, pokemon))
		return true;
	return false;
}

void guardado_pokemons(lista_t *lista, pokedex_t *pokemons)
{
	pokedex_iterar_pokemones(pokemons, ITERAR_ID, alistar_pokemons, lista);
}

void inicializar(struct pokes *poke)
{
	poke->pokemon_1 = calloc(1, sizeof(struct poke_dato));
	if (poke->pokemon_1 == NULL)
		return;
	poke->pokemon_2 = calloc(1, sizeof(struct poke_dato));
	if (poke->pokemon_2 == NULL)
		return;
	poke->pokemon_3 = calloc(1, sizeof(struct poke_dato));
	if (poke->pokemon_3 == NULL)
		return;
	poke->pokemon_4 = calloc(1, sizeof(struct poke_dato));
	if (poke->pokemon_4 == NULL)
		return;
	poke->pokemon_1->nombre = calloc(50, sizeof(char));
	if (poke->pokemon_1->nombre == NULL)
		return;
	poke->pokemon_2->nombre = calloc(50, sizeof(char));
	if (poke->pokemon_2->nombre == NULL)
		return;
	poke->pokemon_3->nombre = calloc(50, sizeof(char));
	if (poke->pokemon_3->nombre == NULL)
		return;
	poke->pokemon_4->nombre = calloc(50, sizeof(char));
	if (poke->pokemon_4->nombre == NULL)
		return;
}

void liberar_memoria_poke_dato(struct pokes *poke)
{
	free(poke->pokemon_1->nombre);
	free(poke->pokemon_2->nombre);
	free(poke->pokemon_3->nombre);
	free(poke->pokemon_4->nombre);

	free(poke->pokemon_1);
	free(poke->pokemon_2);
	free(poke->pokemon_3);
	free(poke->pokemon_4);
}

void asignacion_pokemon_nombre(struct poke_dato *nombre, unsigned num,
			       lista_t *lista)
{
	size_t tamanio = lista_tamanio(lista);
	if (num == tamanio)
		num -= 1;
	struct pokemon *poke = lista_obtener_elemento(lista, (int)num);
	nombre->prop = poke;
	strcpy(nombre->nombre, poke->nombre);
}

struct pokes *asignacion_pokemons(struct pokes *pokes, unsigned *ctx,
				  lista_t *lista)
{
	unsigned poke_1 = ctx[0];
	asignacion_pokemon_nombre(pokes->pokemon_1, poke_1, lista);
	pokes->pokemon_1->pos_x = ctx[1];
	pokes->pokemon_1->pos_y = ctx[2];
	unsigned poke_2 = ctx[3];
	asignacion_pokemon_nombre(pokes->pokemon_2, poke_2, lista);
	pokes->pokemon_2->pos_x = ctx[4];
	pokes->pokemon_2->pos_y = ctx[5];
	unsigned poke_3 = ctx[6];
	asignacion_pokemon_nombre(pokes->pokemon_3, poke_3, lista);
	pokes->pokemon_3->pos_x = ctx[7];
	pokes->pokemon_3->pos_y = ctx[8];
	unsigned poke_4 = ctx[9];
	asignacion_pokemon_nombre(pokes->pokemon_4, poke_4, lista);
	pokes->pokemon_4->pos_x = ctx[1];
	pokes->pokemon_4->pos_y = ctx[5];

	return pokes;
}

//fin codigo tp2 a testear

void pruebas_asignacion()
{
	pokedex_t *pokedex = pokedex_abrir(ARCHIVO_POKEDEX);
	if (pokedex == NULL)
		return;
	lista_t *lista_poke = lista_crear();
	if (lista_poke == NULL)
		return;
	guardado_pokemons(lista_poke, pokedex);
	unsigned seed = 987654321;
	struct pokes *poke = calloc(1, sizeof(struct pokes));
	if (poke == NULL)
		return;
	inicializar(poke);

	unsigned *vec = crear_vector(seed);
	pa2m_afirmar(vec[0] == 1 && vec[8] == 9,
		     "La funcion crear_vector funciona correctamente");
	pa2m_afirmar(
		vec[9] == 1,
		"Se adapta el ultimo digito de la semilla de aparicion correctamente");

	struct pokemon *pokemon1 =
		lista_obtener_elemento(lista_poke, (int)vec[0]);
	struct pokemon *pokemon2 =
		lista_obtener_elemento(lista_poke, (int)vec[3]);
	struct pokemon *pokemon3 =
		lista_obtener_elemento(lista_poke, (int)vec[6]);
	struct pokemon *pokemon4 =
		lista_obtener_elemento(lista_poke, (int)vec[9]);

	poke = asignacion_pokemons(poke, vec, lista_poke);
	pa2m_afirmar(poke->pokemon_1->prop->id == pokemon1->id,
		     "La asignacion del pokemon 1 es correcta id %d",
		     poke->pokemon_1->prop->id);
	pa2m_afirmar(poke->pokemon_1->pos_x == 2,
		     "La posicion x del pokemon 1 es correcta %d",
		     poke->pokemon_1->pos_x);
	pa2m_afirmar(poke->pokemon_1->pos_y == 3,
		     "La posicion y del pokemon 1 es correcta %d",
		     poke->pokemon_1->pos_y);

	pa2m_afirmar(poke->pokemon_2->prop->id == pokemon2->id,
		     "La asignacion del pokemon 2 es correcta id %d",
		     poke->pokemon_2->prop->id);
	pa2m_afirmar(poke->pokemon_2->pos_x == 5,
		     "La posicion x del pokemon 2 es correcta %d",
		     poke->pokemon_2->pos_x);
	pa2m_afirmar(poke->pokemon_2->pos_y == 6,
		     "La posicion y del pokemon 2 es correcta %d",
		     poke->pokemon_2->pos_y);

	pa2m_afirmar(poke->pokemon_3->prop->id == pokemon3->id,
		     "La asignacion del pokemon 3 es correcta id %d",
		     poke->pokemon_3->prop->id);
	pa2m_afirmar(poke->pokemon_3->pos_x == 8,
		     "La posicion x del pokemon 3 es correcta %d",
		     poke->pokemon_3->pos_x);
	pa2m_afirmar(poke->pokemon_3->pos_y == 9,
		     "La posicion y del pokemon 3 es correcta %d",
		     poke->pokemon_3->pos_y);

	pa2m_afirmar(poke->pokemon_4->prop->id == pokemon4->id,
		     "La asignacion del pokemon 4 es correcta id %d",
		     poke->pokemon_4->prop->id);
	pa2m_afirmar(poke->pokemon_4->pos_x == 2,
		     "La posicion x del pokemon 4 es correcta %d",
		     poke->pokemon_4->pos_x);
	pa2m_afirmar(poke->pokemon_4->pos_y == 6,
		     "La posicion y del pokemon 4 es correcta %d",
		     poke->pokemon_4->pos_y);

	free(vec);
	liberar_memoria_poke_dato(poke);
	free(poke);
	lista_destruir(lista_poke);
	pokedex_destruir(pokedex);
}

void pruebas_crear_cola_aparicion()
{
	pokedex_t *pokedex = pokedex_abrir(ARCHIVO_POKEDEX);
	if (pokedex == NULL)
		return;
	lista_t *lista_poke = lista_crear();
	if (lista_poke == NULL)
		return;
	cola_t *cola_test = cola_crear();
	if (cola_test == NULL)
		return;
	unsigned seed = 987654321;
	guardado_pokemons(lista_poke, pokedex);

	unsigned *vec = crear_vector(seed);
	pa2m_afirmar(vec[0] == 1 && vec[8] == 9,
		     "La funcion crear_vector funciona correctamente");
	pa2m_afirmar(
		vec[9] == 1,
		"Se adapta el ultimo digito de la semilla de aparicion correctamente");
	free(vec);

	pa2m_afirmar(
		lista_tamanio(lista_poke) ==
			(size_t)pokedex_cantidad_pokemones(pokedex),
		"Lista de pokemons cuenta con la misma cantidad de pokes que existen en la pokedex");
	crear_cola_spawn(cola_test, lista_poke, seed);
	struct poke_spawn *poke = cola_desencolar(cola_test);
	struct pokemon *poke_l = lista_obtener_elemento(lista_poke, 0);
	pa2m_afirmar(poke->prop->id == poke_l->id,
		     "El 1 pokemon de la cola es correcto");
	free(poke);
	for (size_t i = 1; i < lista_tamanio(lista_poke); i++) {
		poke = cola_desencolar(cola_test);
		poke_l = lista_obtener_elemento(lista_poke, (int)i);
		pa2m_afirmar(poke->prop->id == poke_l->id,
			     "El %d pokemon de la cola es correcto", i + 1);
		free(poke);
	}
	pa2m_afirmar(cola_vacia(cola_test), "La cola se vacia correctamente");

	cola_destruir(cola_test);
	lista_destruir(lista_poke);
	pokedex_destruir(pokedex);
}

void dummy_action(void *ctx)
{
	int *contador = (int *)ctx;
	(*contador)++;
}

void prueba_menu_1()
{
	menu_t *menu = menu_create(8);
	int contador = 0;
	bool resultado;
	bool confirmar = false;
	pa2m_afirmar(menu != NULL && menu->cap == 8,
		     "El menu se crea correctamente");
	confirmar = menu_add_item_key(menu, 'A', "se añade clave", NULL, NULL);
	pa2m_afirmar(confirmar == true, "Se agrega una key correctamente");

	resultado = menu_add_item_key(menu, 'A', "Opción dummy", dummy_action,
				      &contador);
	pa2m_afirmar(resultado, "Se agrega item con clave 'A' correctamente");

	resultado = menu_add_item_key(menu, 'B', "Otra opción", dummy_action,
				      &contador);
	pa2m_afirmar(resultado, "Se agrega item con clave 'B' correctamente");

	resultado = menu_add_item_key(menu, 'C', "Tercera opción", dummy_action,
				      &contador);
	pa2m_afirmar(
		resultado,
		"Se agrega item con clave 'C' (redimensionamiento) correctamente");
	menu_destroy(menu);
}

int main()
{
	pa2m_nuevo_grupo("PRUEBAS TP2");
	pa2m_nuevo_grupo("Pruebas cola_aparicion");
	pruebas_crear_cola_aparicion();
	pa2m_nuevo_grupo("Pruebas asignacion pokemon");
	pruebas_asignacion();

	pa2m_nuevo_grupo("Pruebas TDA Menu");
	prueba_menu_1();

	return pa2m_mostrar_reporte();
}
