#include "tp2.h"

void drawPikachu()
{
	printf(ANSI_COLOR_YELLOW "    ,___          .-;'\n");
	printf("    \"-.\\_...._/` .'\n");
	printf("         \\        /\n");
	printf("         /()   () \\\n");
	printf("       |   \\__/   |\n");
	printf("       |          |\n");
	printf("        \\  '---'  /\n");
	printf("         '-.____.-'\n" ANSI_COLOR_WHITE);
}

void drawPokemon()
{
	printf("____   ___  |   /  _____         ___        \n");
	printf("|   | |   | |  /   |      |\\ /| |   | |\\  |\n");
	printf("----  |   | ---    ----   | v | |   | | \\ |\n");
	printf("|     |   | |  \\   |      |   | |   | |  \\|\n");
	printf("|      ---  |   \\  -----  |   |  ---  |   |\n");
}

void conversor_jugador_2(struct pokes *pokes)
{
	pokes->pokemon_1->pos_x += 24;
	pokes->pokemon_2->pos_x += 24;
	pokes->pokemon_3->pos_x += 24;
	pokes->pokemon_4->pos_x += 24;
}

void mini_conversor_jugador_2(struct poke_dato *poke)
{
	poke->pos_x += 24;
}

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

void siguiente_pokemon(struct poke_dato *pokemon_capturado, lista_t *lista,
		       cola_t *spawn_cue_envio, cola_t *spawn_cue_entrante,
		       cola_t *sig_poke, unsigned num)
{
	if (!cola_vacia(sig_poke)) {
		struct poke_spawn *poke = cola_desencolar(sig_poke);
		if (!cola_vacia(spawn_cue_entrante)) {
			struct pokemon *poke_cola =
				cola_frente(spawn_cue_entrante);
			if (poke_cola->tipo == pokemon_capturado->prop->tipo) {
				cola_desencolar(spawn_cue_entrante);
			}
		}
		cola_encolar(spawn_cue_envio, pokemon_capturado->prop);
		pokemon_capturado->prop = poke->prop;
		strcpy(pokemon_capturado->nombre, poke->prop->nombre);
		pokemon_capturado->pos_x = poke->pos_x;
		pokemon_capturado->pos_y = poke->pos_y;
		if (poke != NULL)
			free(poke);
	} else {
		crear_cola_spawn(sig_poke, lista, num);
		siguiente_pokemon(pokemon_capturado, lista, spawn_cue_envio,
				  spawn_cue_entrante, sig_poke, num);
	}
}

void pokemon_capturado(struct jugador *player, struct poke_dato *pokemon,
		       lista_t *lista_poke, cola_t *spawn_cue_envio,
		       cola_t *spawn_cue_entrante, unsigned num)
{
	pila_apilar(player->capturados, pokemon->prop);
	siguiente_pokemon(pokemon, lista_poke, spawn_cue_envio,
			  spawn_cue_entrante, player->siguiente_poke, num);
}

void captura_pokemon(struct jugador *p1, struct jugador *p2, struct juego *game)
{
	if (p1->x == p1->poke->pokemon_1->pos_x &&
	    p1->y == p1->poke->pokemon_1->pos_y) {
		pokemon_capturado(p1, p1->poke->pokemon_1, game->lista_poke,
				  game->cola_spawn_j2, game->cola_spawn_j1,
				  game->semilla_aparicion_poke);
	}
	if (p1->x == p1->poke->pokemon_2->pos_x &&
	    p1->y == p1->poke->pokemon_2->pos_y) {
		pokemon_capturado(p1, p1->poke->pokemon_2, game->lista_poke,
				  game->cola_spawn_j2, game->cola_spawn_j1,
				  game->semilla_aparicion_poke);
	}
	if (p1->x == p1->poke->pokemon_3->pos_x &&
	    p1->y == p1->poke->pokemon_3->pos_y) {
		pokemon_capturado(p1, p1->poke->pokemon_3, game->lista_poke,
				  game->cola_spawn_j2, game->cola_spawn_j1,
				  game->semilla_aparicion_poke);
	}
	if (p1->x == p1->poke->pokemon_4->pos_x &&
	    p1->y == p1->poke->pokemon_4->pos_y) {
		pokemon_capturado(p1, p1->poke->pokemon_4, game->lista_poke,
				  game->cola_spawn_j2, game->cola_spawn_j1,
				  game->semilla_aparicion_poke);
	}
	if (p2->x == p2->poke->pokemon_1->pos_x &&
	    p2->y == p2->poke->pokemon_1->pos_y) {
		pokemon_capturado(p2, p2->poke->pokemon_1, game->lista_poke,
				  game->cola_spawn_j1, game->cola_spawn_j2,
				  game->semilla_aparicion_poke);
		mini_conversor_jugador_2(p2->poke->pokemon_1);
	}
	if (p2->x == p2->poke->pokemon_2->pos_x &&
	    p2->y == p2->poke->pokemon_2->pos_y) {
		pokemon_capturado(p2, p2->poke->pokemon_2, game->lista_poke,
				  game->cola_spawn_j1, game->cola_spawn_j2,
				  game->semilla_aparicion_poke);
		mini_conversor_jugador_2(p2->poke->pokemon_2);
	}
	if (p2->x == p2->poke->pokemon_3->pos_x &&
	    p2->y == p2->poke->pokemon_3->pos_y) {
		pokemon_capturado(p2, p2->poke->pokemon_3, game->lista_poke,
				  game->cola_spawn_j1, game->cola_spawn_j2,
				  game->semilla_aparicion_poke);
		mini_conversor_jugador_2(p2->poke->pokemon_3);
	}
	if (p2->x == p2->poke->pokemon_4->pos_x &&
	    p2->y == p2->poke->pokemon_4->pos_y) {
		pokemon_capturado(p2, p2->poke->pokemon_4, game->lista_poke,
				  game->cola_spawn_j1, game->cola_spawn_j2,
				  game->semilla_aparicion_poke);
		mini_conversor_jugador_2(p2->poke->pokemon_4);
	}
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

unsigned seleccion_pokemon(unsigned semilla, struct pokes *poke_1,
			   struct pokes *poke_2, lista_t *lista_p)
{
	unsigned seed = semilla;
	if (seed == ZERO) {
		unsigned new_seed = (unsigned)rand();
		seed = new_seed;
	}
	unsigned save_seed = seed;
	unsigned vec[10];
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
	poke_1 = asignacion_pokemons(poke_1, vec, lista_p);
	poke_2 = asignacion_pokemons(poke_2, vec, lista_p);
	return save_seed;
}

int color_iniciales(struct poke_dato *poke)
{
	if (poke->prop->tipo == 0)
		return printf(ANSI_COLOR_BLUE "%c" ANSI_COLOR_WHITE,
			      poke->nombre[0]);
	if (poke->prop->tipo == 1)
		return printf(ANSI_COLOR_RED "%c" ANSI_COLOR_WHITE,
			      poke->nombre[0]);
	if (poke->prop->tipo == 2)
		return printf(ANSI_COLOR_GREEN "%c" ANSI_COLOR_WHITE,
			      poke->nombre[0]);
	if (poke->prop->tipo == 3)
		return printf(ANSI_COLOR_BOLD "%c" ANSI_COLOR_WHITE,
			      poke->nombre[0]);
	if (poke->prop->tipo == 4)
		return printf(ANSI_COLOR_YELLOW "%c" ANSI_COLOR_WHITE,
			      poke->nombre[0]);
	if (poke->prop->tipo == 5)
		return printf(ANSI_COLOR_BOLD "%c" ANSI_COLOR_WHITE,
			      poke->nombre[0]);
	return 0;
}

void actualizar_pantallas(unsigned j1x, unsigned j1y, unsigned j2x,
			  unsigned j2y, struct juego *juego)
{
	struct pokes *jugador_1 = juego->jugadores[0].poke;
	struct pokes *jugador_2 = juego->jugadores[1].poke;

	for (int pos_y = 0; pos_y < TABLA_Y_MAXIMO; pos_y++) {
		for (int pos_x = 0; pos_x < TABLA_X_MAXIMO; pos_x++) {
			if (pos_y == 0) {
				if (pos_x < 14 || pos_x > 23)
					printf("#");
				else
					printf(" ");
			} else if (pos_y == 13) {
				if (pos_x < 14 || pos_x > 23)
					printf("#");
				else
					printf(" ");
			} else {
				if (pos_x == 0)
					printf("#");
				if (pos_x < 12) {
					if (pos_y == j1y && pos_x == j1x) {
						printf(ANSI_COLOR_CYAN
						       "@" ANSI_COLOR_WHITE);
					} else if (pos_x == jugador_1->pokemon_1
								    ->pos_x &&
						   pos_y == jugador_1->pokemon_1
								    ->pos_y) {
						color_iniciales(
							jugador_1->pokemon_1);
					} else if (pos_x == jugador_1->pokemon_2
								    ->pos_x &&
						   pos_y == jugador_1->pokemon_2
								    ->pos_y) {
						color_iniciales(
							jugador_1->pokemon_2);
					} else if (pos_x == jugador_1->pokemon_3
								    ->pos_x &&
						   pos_y == jugador_1->pokemon_3
								    ->pos_y) {
						color_iniciales(
							jugador_1->pokemon_3);
					} else if (pos_x == jugador_1->pokemon_4
								    ->pos_x &&
						   pos_y == jugador_1->pokemon_4
								    ->pos_y) {
						color_iniciales(
							jugador_1->pokemon_4);
					} else {
						printf(" ");
					}
				}
				if (pos_x > 23) {
					if (pos_y == j2y && pos_x == j2x) {
						printf(ANSI_COLOR_GREEN
						       "@" ANSI_COLOR_WHITE);
					} else if (pos_x == jugador_2->pokemon_1
								    ->pos_x &&
						   pos_y == jugador_2->pokemon_1
								    ->pos_y) {
						color_iniciales(
							jugador_2->pokemon_1);
					} else if (pos_x == jugador_2->pokemon_2
								    ->pos_x &&
						   pos_y == jugador_2->pokemon_2
								    ->pos_y) {
						color_iniciales(
							jugador_2->pokemon_2);
					} else if (pos_x == jugador_2->pokemon_3
								    ->pos_x &&
						   pos_y == jugador_2->pokemon_3
								    ->pos_y) {
						color_iniciales(
							jugador_2->pokemon_3);
					} else if (pos_x == jugador_2->pokemon_4
								    ->pos_x &&
						   pos_y == jugador_2->pokemon_4
								    ->pos_y) {
						color_iniciales(
							jugador_2->pokemon_4);
					} else {
						printf(" ");
					}
				}
				if (pos_x == 12)
					printf("#");
				if (pos_x == 23)
					printf("#");
				if (pos_x > 12 && pos_x < 23) {
					printf(" ");
				}
			}
		}
		printf("#\n");
	}
	printf("\n\n");
}

int ultima_cap_aux(struct pokemon *poke)
{
	if (poke->tipo == 0)
		return printf("Ultima captura: " ANSI_COLOR_BLUE
			      "%s\t" ANSI_COLOR_WHITE,
			      poke->nombre);
	if (poke->tipo == 1)
		return printf("Ultima captura: " ANSI_COLOR_RED
			      "%s\t" ANSI_COLOR_WHITE,
			      poke->nombre);
	if (poke->tipo == 2)
		return printf("Ultima captura: " ANSI_COLOR_GREEN
			      "%s\t" ANSI_COLOR_WHITE,
			      poke->nombre);
	if (poke->tipo == 3)
		return printf("Ultima captura:  " ANSI_COLOR_BOLD
			      "%s\t" ANSI_COLOR_WHITE,
			      poke->nombre);
	if (poke->tipo == 4)
		return printf("Ultima captura: " ANSI_COLOR_YELLOW
			      "%s\t" ANSI_COLOR_WHITE,
			      poke->nombre);
	if (poke->tipo == 5)
		return printf("Ultima captura: " ANSI_COLOR_BOLD
			      "%s\t" ANSI_COLOR_WHITE,
			      poke->nombre);
	return 0;
}

int ultima_captura(pila_t *capturas)
{
	if (capturas == NULL) {
		return ZERO;
	}
	struct pokemon *poke = pila_tope(capturas);
	if (poke == NULL)
		return ZERO;
	return ultima_cap_aux(poke);
}

char *pasaje_tipo_poke(int tipo)
{
	if (tipo == 0)
		return "AGUA";
	if (tipo == 1)
		return "FUEGO";
	if (tipo == 2)
		return "PLANTA";
	if (tipo == 3)
		return "ROCA";
	if (tipo == 4)
		return "ELECTRICO";
	if (tipo == 5)
		return "NORMAL";
	return "VACIO";
}

int tipo_ansi(int tipo)
{
	if (tipo == 0)
		return printf("\nTipo: " ANSI_COLOR_BLUE "%s" ANSI_COLOR_WHITE,
			      pasaje_tipo_poke(tipo));
	if (tipo == 1)
		return printf("\nTipo: " ANSI_COLOR_RED "%s" ANSI_COLOR_WHITE,
			      pasaje_tipo_poke(tipo));
	if (tipo == 2)
		return printf("\nTipo: " ANSI_COLOR_GREEN "%s" ANSI_COLOR_WHITE,
			      pasaje_tipo_poke(tipo));
	if (tipo == 3)
		return printf("\nTipo: " ANSI_COLOR_BOLD "%s" ANSI_COLOR_WHITE,
			      pasaje_tipo_poke(tipo));
	if (tipo == 4)
		return printf("\nTipo: " ANSI_COLOR_YELLOW
			      "%s" ANSI_COLOR_WHITE,
			      pasaje_tipo_poke(tipo));
	if (tipo == 5)
		return printf("\nTipo: " ANSI_COLOR_BOLD "%s" ANSI_COLOR_WHITE,
			      pasaje_tipo_poke(tipo));
	return 0;
}

int tipo_ultima_captura(pila_t *capturas)
{
	if (capturas == NULL) {
		return ZERO;
	}
	struct pokemon *poke = pila_tope(capturas);
	if (poke == NULL)
		return ZERO;
	return tipo_ansi(poke->tipo);
}

int logica_del_juego(int tecla, void *ctx)
{
	struct juego *juego = ctx;
	size_t puntaje_j1 = 0;
	size_t puntaje_j2 = 0;

	esconder_cursor();

	tecla = tolower(tecla);

	if (tecla == 'w') {
		juego->jugadores[0].y--;
	} else if (tecla == 's') {
		juego->jugadores[0].y++;
	} else if (tecla == 'a') {
		juego->jugadores[0].x--;
	} else if (tecla == 'd') {
		juego->jugadores[0].x++;
	} else if (tecla == TECLA_ARRIBA) {
		juego->jugadores[1].y--;
	} else if (tecla == TECLA_ABAJO) {
		juego->jugadores[1].y++;
	} else if (tecla == TECLA_IZQUIERDA) {
		juego->jugadores[1].x--;
	} else if (tecla == TECLA_DERECHA) {
		juego->jugadores[1].x++;
	} else if (tecla == 'q') {
		printf("Saliendo....\n");
		mostrar_cursor();
		return 1;
	}

	if (juego->jugadores[0].x > 50)
		juego->jugadores[0].x = 0;
	if (juego->jugadores[0].y < 1)
		juego->jugadores[0].y = 1;
	if (juego->jugadores[0].x > 11)
		juego->jugadores[0].x = 11;
	if (juego->jugadores[0].y > 12)
		juego->jugadores[0].y = 12;

	if (juego->jugadores[1].x < 24)
		juego->jugadores[1].x = 24;
	if (juego->jugadores[1].y < 1)
		juego->jugadores[1].y = 1;
	if (juego->jugadores[1].x > 35)
		juego->jugadores[1].x = 35;
	if (juego->jugadores[1].y > 12)
		juego->jugadores[1].y = 12;

	if (tecla != 0) {
		borrar_pantalla();
		printf("\tTiempo restante: %us\n",
		       juego->iteraciones_restantes / 5);
		printf("\nSemilla: " ANSI_COLOR_MAGENTA ANSI_COLOR_BOLD
		       "%u\n\n" ANSI_COLOR_RESET,
		       juego->semilla);

		captura_pokemon(&juego->jugadores[0], &juego->jugadores[1],
				juego);
		actualizar_pantallas(juego->jugadores[0].x,
				     juego->jugadores[0].y,
				     juego->jugadores[1].x,
				     juego->jugadores[1].y, juego);

		printf(ANSI_COLOR_CYAN "\tJugador 1: \n" ANSI_COLOR_WHITE);
		ultima_captura(juego->jugadores[0].capturados);
		tipo_ultima_captura(juego->jugadores[0].capturados);
		printf(ANSI_COLOR_GREEN "\n\n\tJugador 2: \n" ANSI_COLOR_WHITE);
		ultima_captura(juego->jugadores[1].capturados);
		tipo_ultima_captura(juego->jugadores[1].capturados);

		printf("\n\nPokemon a capturar jugador 1 ");
		if (!cola_vacia(juego->cola_spawn_j1)) {
			struct pokemon *poke =
				cola_frente(juego->cola_spawn_j1);
			tipo_ansi(poke->tipo);
		}
		puntaje_j1 = cola_tamanio(juego->cola_spawn_j1);
		printf("\nPuntos restantes J1:  " ANSI_COLOR_RED
		       "%lu\n" ANSI_COLOR_WHITE,
		       (10 - puntaje_j1));
		printf("\nPokemon a capturar jugador 2 ");
		if (!cola_vacia(juego->cola_spawn_j2)) {
			struct pokemon *poke_2 =
				cola_frente(juego->cola_spawn_j2);
			tipo_ansi(poke_2->tipo);
		}
		puntaje_j2 = cola_tamanio(juego->cola_spawn_j2);
		printf("\nPuntos restantes J2:  " ANSI_COLOR_RED
		       "%lu\n" ANSI_COLOR_WHITE,
		       (10 - puntaje_j2));
		printf("\nPresione Q para salir\n");
	}
	if (cola_tamanio(juego->cola_spawn_j1) > 9) {
		printf("\nJUGADOR 2 GANA!!!\n");
		mostrar_cursor();
		return 1;
	}
	if (cola_tamanio(juego->cola_spawn_j2) > 9) {
		printf("\nJUGADOR 1 GANA!!!\n");
		mostrar_cursor();
		return 1;
	}

	juego->iteraciones_restantes--;
	return juego->iteraciones_restantes == 0;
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

void play(unsigned int seed)
{
	struct jugador j1 = { .x = 0, .y = 12 };
	struct jugador j2 = { .x = 24, .y = 12 };

	struct juego *juego = calloc(1, sizeof(struct juego));
	if (juego == NULL)
		return;
	juego->jugadores[0] = j1;
	juego->jugadores[1] = j2;
	juego->iteraciones_restantes = 1 * 60 * 5;
	juego->jugadores[0].poke = calloc(1, sizeof(struct pokes));
	if (juego->jugadores[0].poke == NULL)
		return;
	juego->jugadores[1].poke = calloc(1, sizeof(struct pokes));
	if (juego->jugadores[1].poke == NULL)
		return;
	juego->jugadores[0].capturados = pila_crear();
	if (juego->jugadores[0].capturados == NULL)
		return;
	juego->jugadores[1].capturados = pila_crear();
	if (juego->jugadores[1].capturados == NULL)
		return;
	juego->lista_poke = lista_crear();
	if (juego->lista_poke == NULL)
		return;
	juego->jugadores[0].siguiente_poke = cola_crear();
	if (juego->jugadores[0].siguiente_poke == NULL)
		return;
	juego->jugadores[1].siguiente_poke = cola_crear();
	if (juego->jugadores[1].siguiente_poke == NULL)
		return;

	juego->cola_spawn_j1 = cola_crear();
	if (juego->cola_spawn_j1 == NULL)
		return;
	juego->cola_spawn_j2 = cola_crear();
	if (juego->cola_spawn_j2 == NULL)
		return;
	pokedex_t *pokedex = pokedex_abrir(ARCHIVO_POKEDEX);
	if (pokedex == NULL)
		return;
	guardado_pokemons(juego->lista_poke, pokedex);

	srand((unsigned)time(NULL));
	juego->semilla = seed;

	juego->semilla_aparicion_poke = (unsigned)rand();

	inicializar(juego->jugadores[0].poke);
	inicializar(juego->jugadores[1].poke);

	borrar_pantalla();
	printf("Presione cualquier tecla para iniciar.....\n");

	juego->semilla =
		seleccion_pokemon(juego->semilla, juego->jugadores[0].poke,
				  juego->jugadores[1].poke, juego->lista_poke);
	conversor_jugador_2(juego->jugadores[1].poke);

	crear_cola_spawn(juego->jugadores[0].siguiente_poke, juego->lista_poke,
			 juego->semilla_aparicion_poke);
	crear_cola_spawn(juego->jugadores[1].siguiente_poke, juego->lista_poke,
			 juego->semilla_aparicion_poke);

	game_loop(logica_del_juego, juego);

	destruir_cola_spawn(juego->jugadores[0].siguiente_poke);
	destruir_cola_spawn(juego->jugadores[1].siguiente_poke);

	liberar_memoria_poke_dato(juego->jugadores[0].poke);
	liberar_memoria_poke_dato(juego->jugadores[1].poke);
	free(juego->jugadores[0].poke);
	free(juego->jugadores[1].poke);
	pila_destruir(juego->jugadores[0].capturados);
	pila_destruir(juego->jugadores[1].capturados);
	cola_destruir(juego->jugadores[0].siguiente_poke);
	cola_destruir(juego->jugadores[1].siguiente_poke);
	cola_destruir(juego->cola_spawn_j1);
	cola_destruir(juego->cola_spawn_j2);
	lista_destruir(juego->lista_poke);

	pokedex_destruir(pokedex);
	free(juego);
}

void limpiar_buffer()
{
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF)
		;
}

void play_random()
{
	play(0);
}

void play_preset()
{
	char *seed_c = malloc(50 * sizeof(char));
	if (seed_c == NULL)
		return;
	printf("\nIngrese la semilla deseada (min 9 caracteres): ");
	limpiar_buffer();
	seed_c = fgets(seed_c, 50, stdin);
	unsigned long seed_l = strtoul(seed_c, NULL, 10);
	unsigned int seed = (unsigned int)seed_l;
	free(seed_c);
	play(seed);
}

void funcion_print(struct pokemon *pokemon)
{
	printf("Id: %d, Nombre: %s, Tipo: %d, Fuerza: %d, Destreza: %d, Inteligencia: %d\n",
	       pokemon->id, pokemon->nombre, pokemon->tipo, pokemon->fuerza,
	       pokemon->destreza, pokemon->inteligencia);
}

bool busco_por_id(struct pokemon *pokemon, void *ctx)
{
	if (pokemon->id == (unsigned)atoi(ctx)) {
		funcion_print(pokemon);
		return false;
	}
	return true;
}

bool busco_por_nombre(struct pokemon *pokemon, void *ctx)
{
	if (strcmp(pokemon->nombre, ctx) == 0) {
		funcion_print(pokemon);
		return false;
	}
	return true;
}

bool mostrar_pokemon(struct pokemon *pokemon, void *ctx)
{
	funcion_print(pokemon);
	return true;
}

char *ingreso_nombre_id_poke()
{
	char *nombre = malloc(sizeof(char) * 50);
	if (nombre == NULL)
		return ZERO;
	printf("\nIngrese el dato del pokemon que desea buscar: ");
	limpiar_buffer();
	nombre = fgets(nombre, 50, stdin);
	if (nombre == NULL) {
		printf("Error al leer el nombre.\n");
		return ZERO;
	}
	size_t len = strlen(nombre);
	if (len > 0 && nombre[len - 1] == '\n') {
		nombre[len - 1] = '\0';
	}
	return nombre;
}

void buscar_pokemon_name()
{
	pokedex_t *pokedex = pokedex_abrir(ARCHIVO_POKEDEX);
	if (pokedex == NULL)
		return;
	char *nombre = ingreso_nombre_id_poke();
	if (nombre[0] != '\0')
		nombre[0] = (char)toupper((unsigned char)nombre[0]);
	printf("Buscando al Pokémon: \"%s\"\n", nombre);
	pokedex_iterar_pokemones(pokedex, ITERAR_NOMBRE, busco_por_nombre,
				 nombre);
	free(nombre);
	pokedex_destruir(pokedex);
}

void buscar_pokemon_id()
{
	pokedex_t *pokedex = pokedex_abrir(ARCHIVO_POKEDEX);
	if (pokedex == NULL)
		return;
	char *id = ingreso_nombre_id_poke();
	printf("Buscando al Pokémon: \"%s\"\n", id);
	pokedex_iterar_pokemones(pokedex, ITERAR_ID, busco_por_id, id);
	free(id);
	pokedex_destruir(pokedex);
}

void mostrar_pokemones_nombre()
{
	pokedex_t *pokedex = pokedex_abrir(ARCHIVO_POKEDEX);
	if (pokedex == NULL)
		return;
	printf("\nPokemones ordenados por nombre:\n");
	pokedex_iterar_pokemones(pokedex, ITERAR_NOMBRE, mostrar_pokemon, NULL);
	pokedex_destruir(pokedex);
}

void mostrar_pokemon_id()
{
	pokedex_t *pokedex = pokedex_abrir(ARCHIVO_POKEDEX);
	if (pokedex == NULL)
		return;
	printf("\nPokemones odenados por id: \n");
	pokedex_iterar_pokemones(pokedex, ITERAR_ID, mostrar_pokemon, NULL);
	pokedex_destruir(pokedex);
}

void menu_buscar()
{
	menu_t *buscar_menu = menu_create(4);
	menu_add_item_key(buscar_menu, 'N', "Buscar por nombre",
			  buscar_pokemon_name, NULL);
	menu_add_item_key(buscar_menu, 'I', "Buscar por id", buscar_pokemon_id,
			  NULL);
	while (menu_run_key(buscar_menu, 'A'))
		;
	menu_destroy(buscar_menu);
}

void menu_mostrar()
{
	menu_t *mostrar_menu = menu_create(4);
	menu_add_item_key(mostrar_menu, 'N', "Mostrar por nombre",
			  mostrar_pokemones_nombre, NULL);
	menu_add_item_key(mostrar_menu, 'I', "Mostrar por id",
			  mostrar_pokemon_id, NULL);
	while (menu_run_key(mostrar_menu, 'A'))
		;
	menu_destroy(mostrar_menu);
}

void menu_principal()
{
	drawPokemon();
	drawPikachu();
	menu_t *main_menu = menu_create(8);
	menu_add_item_key(main_menu, 'J', "Jugar con semilla aleatoria",
			  play_random, NULL);
	menu_add_item_key(main_menu, 'S', "Jugar con semilla", play_preset,
			  NULL);
	menu_add_item_key(main_menu, 'B', "Buscar pokemon en la pokedex",
			  menu_buscar, NULL);
	menu_add_item_key(main_menu, 'M', "Mostrar pokemones de la pokedex",
			  menu_mostrar, NULL);
	while (menu_run_key(main_menu, 'Q'))
		;
	menu_destroy(main_menu);
}

int main(int argc, char *argv[])
{
	menu_principal();
	return 0;
}
