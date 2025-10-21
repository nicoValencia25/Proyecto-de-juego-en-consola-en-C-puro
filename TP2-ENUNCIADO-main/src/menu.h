#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include <stddef.h>

typedef void (*MenuAction)(void *ctx);

typedef struct menu menu_t;

/*
 * inicializa la estructura dinamicamente
 * recibe por parametro una capacidad deseada
 * retorna el menu
 */
menu_t *menu_create(size_t cap);

/*
 * recibe el menu, la clave, una label , una funcion de accion y un ctx
 * agrega el nuevo elemento al menu
 */
bool menu_add_item_key(menu_t *menu, char key, const char *label,
		       MenuAction action, void *ctx);

/*
 * lee una entrada (tecla) y mediante comparacion con claves del menu
 * ejecuta la accion asociada al elemento correspondiente
 */
bool menu_run_key(menu_t *menu, char key);

/*
 * libera la memoria asignada al menu
 */
void menu_destroy(menu_t *menu);

#endif //MENU_H
