#ifndef TP2_H
#define TP2_H

#include "extra/engine.h"
#include "extra/ansi.h"
#include "src/menu.h"
#include "src/pokedex.h"
#include "src/cola.h"
#include "src/lista.h"
#include "src/pila.h"
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ARCHIVO_POKEDEX "datos/pokedex.csv"
#define ZERO 0

#define TABLA_X_MAXIMO 36
#define TABLA_Y_MAXIMO 14

#define J1_X_MAX 12
#define J1_Y_MAX 13

#define J2_X_MIN 24
#define J2_X_MAX 36
#define J2_Y_MAX 13

struct poke_dato {
	char *nombre;
	unsigned pos_x;
	unsigned pos_y;
	struct pokemon *prop;
};

struct pokes {
	struct poke_dato *pokemon_1;
	struct poke_dato *pokemon_2;
	struct poke_dato *pokemon_3;
	struct poke_dato *pokemon_4;
};

struct poke_spawn {
	struct pokemon *prop;
	unsigned pos_x;
	unsigned pos_y;
};

struct jugador {
	unsigned x;
	unsigned y;
	struct pokes *poke;
	pila_t *capturados;
	cola_t *siguiente_poke;
};

struct juego {
	struct jugador jugadores[2];
	unsigned iteraciones_restantes;
	unsigned semilla_aparicion_poke;
	unsigned int semilla;
	lista_t *lista_poke;
	cola_t *cola_spawn_j1;
	cola_t *cola_spawn_j2;
};

/*
 *Toma los pokemons almacenados en el struct pokes del jugador y los desplaza en eje x 24 caraxteres
 *
 *
 */
void conversor_jugador_2(struct pokes *pokes);

/*
 * toma la posicion de un pokemon y lo deplaza 24 caracteres en eje x
 */
void mini_conversor_jugador_2(struct poke_dato *poke);

/*
 * toma un numero y retorna un vector que contiene todos sus digitos
 */
unsigned *crear_vector(unsigned numero);

/*
 * recibe una cola, una lista y un numero
 *
 * almacena todos los elementos en la lista en la cola en el formato struct poke_spawn
 * el numero es para generar el vector llamando a la funcion crear_vector
 */
void crear_cola_spawn(cola_t *cola, lista_t *lista, unsigned numero);

/*
 * destruye la cola de struct poke_spawn
 */
void destruir_cola_spawn(cola_t *cola);

/*
 * recibe el pokemon capturado, una lista de pokemons, la cola de combinaciones del rival, la cola de combinaciones propia, la cola de aparicion de pokemon propia y un numero (semilla)
 * si se vacia la cola de apariciones se crea una nueva y se llama recursivamente a la funcion
 *
 * la funcion modifica las colas pasadas por referencia y el poke_dato pero no retorna nada.
 */
void siguiente_pokemon(struct poke_dato *pokemon_capturado, lista_t *lista,
		       cola_t *spawn_cue_envio, cola_t *spawn_cue_entrante,
		       cola_t *sig_poke, unsigned num);

/*
 * recibe el struct del jugador, el pokemon capturado
 * la lista de pokemones
 * las colas de combinaciones del rival y propias y un numero (semilla)
 * apila el pokemon capturado y hace una llamada a la funcion siguient_pokemon
 */
void pokemon_capturado(struct jugador *player, struct poke_dato *pokemon,
		       lista_t *lista_poke, cola_t *spawn_cue_envio,
		       cola_t *spawn_cue_entrante, unsigned num);

/*
 * recibe el struct de ambos jugadores y el del juego
 * se encarga de controlar las posiciones de los pokemons y de los jugadores
 * por una posible captura
 */
void captura_pokemon(struct jugador *p1, struct jugador *p2,
		     struct juego *game);

/*
 * inicializa el struct poke
 */
void inicializar(struct pokes *poke);

/*
 * libera el struct poke
 */
void liberar_memoria_poke_dato(struct pokes *poke);

/*
 * recibe el poke_dato, un numero y la lista de pokemones
 * le asigna al poke_dato el pokemon que se encuentra en la posicion de la lista
 * indicada por el numero
 */
void asignacion_pokemon_nombre(struct poke_dato *nombre, unsigned num,
			       lista_t *lista);

/*
 * recibe un struct pokes, un ctx y una lista
 * el contexto seria el vector con la semilla del juego
 * se encarga de asignar posicion y nombre a los pokemons del struct
 * devuelve el struct actualizado
 */
struct pokes *asignacion_pokemons(struct pokes *pokes, unsigned *ctx,
				  lista_t *lista);

/*
 * toma la semilla y la transforma en un vector
 * para luego pasarla por referencia a la funcion asignacion_pokemons
 * retorna la semilla original o la generada si no se paso ninguna por referencia
 */
unsigned seleccion_pokemon(unsigned semilla, struct pokes *poke_1,
			   struct pokes *poke_2, lista_t *lista_p);

/*
 * le da color a las iniciales de los pokemons del campo de juego
 */
int color_iniciales(struct poke_dato *poke);

/*
 * dibuja en consola el tablero de juego utilizando las posiciones de los jugadores
 * y los datos del juego.
 */
void actualizar_pantallas(unsigned j1x, unsigned j1y, unsigned j2x,
			  unsigned j2y, struct juego *juego);

/*
 * da color
 */
int ultima_cap_aux(struct pokemon *poke);

/*
 * obtiene el tope de pila
 * retorna la funcion auxiliar ultima_cap_aux
 */
int ultima_captura(pila_t *capturas);

/*
 * recibe un tipo de pokemon y devuelve un char* con su tipo en estilo string
 */
char *pasaje_tipo_poke(int tipo);

/*
 * da color
 */
int tipo_ansi(int tipo);

/*
 * accede a pila tope y retorna tipo_ansi
 */
int tipo_ultima_captura(pila_t *capturas);

/*
 * recibe la tecla precionada y el struct juego del juego
 * opera la logica del juego
 * retorna iteraciones restantes en 0 o 1 si se termina el juego
 */
int logica_del_juego(int tecla, void *ctx);

/*
 * inserta el pokeomn en una lista pasada como ctx
 * true si se inserto
 * false si dio error
 */
bool alistar_pokemons(struct pokemon *pokemon, void *ctx);

/*
 * toma lo necesario para realizar una llamada
 * a la funcion pokedex_iterar_pokemones del tp1
 */
void guardado_pokemons(lista_t *lista, pokedex_t *pokemons);

/*
 * recibe la semilla
 * se encarga de poner en funcionamiento el juego y todos sus sistemas.
 */
void play(unsigned int seed);

/*
 * limpia buffer de stdin para escribir en la consola
 */
void limpiar_buffer();

/*
 * llama a la funcion play con semilla igual a 0
 */
void play_random();

/*
 * llama a la funcion play con la semilla predefinida
 */
void play_preset();

#endif //TP2_H
