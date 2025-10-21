#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

const char *my_strdup(const char *s)
{
	const char *copia = malloc(strlen(s) + 1);
	if (copia == NULL) {
		return NULL;
	}
	memcpy((void *)copia, (const void *)s, strlen(s) + 1);
	return copia;
}

menu_t *menu_create(size_t cap)
{
	menu_t *m = malloc(sizeof *m);
	if (!m)
		return NULL;
	m->items = calloc(cap, sizeof *m->items);
	if (!m->items) {
		free(m);
		return NULL;
	}
	m->size = 0;
	m->cap = cap;
	return m;
}

bool menu_add_item_key(menu_t *m, char key, const char *label,
		       MenuAction action, void *ctx)
{
	if (m->size == m->cap) {
		size_t nc = m->cap * 2;
		MenuItem *tmp = realloc(m->items, nc * sizeof *tmp);
		if (!tmp)
			return false;
		m->items = tmp;
		m->cap = nc;
	}
	MenuItem *it = &m->items[m->size++];
	it->key = (int)toupper((char)key);
	it->label = (char *)my_strdup(label);
	it->action = action;
	it->ctx = ctx;
	return it->label != NULL;
}

bool menu_run_key(menu_t *m, char key)
{
	int c;
	printf("\n--- Menú ---\n");
	for (size_t i = 0; i < m->size; i++) {
		printf("  %c) %s\n", m->items[i].key, m->items[i].label);
	}
	printf("  %c) Salir/Regresar\n", key);
	printf("Opción: ");

	do {
		c = getchar();
		if (c == EOF)
			return false;
	} while (isspace(c));

	c = toupper(c);

	while (c != '\n') {
		if (c == toupper(key)) {
			printf("Saliendo...\n");
			return false;
		}
		for (size_t i = 0; i < m->size; i++) {
			if (m->items[i].key == c) {
				m->items[i].action(m->items[i].ctx);
				return true;
			}
		}
		puts("Opción inválida.");
		return true;
	}
	return false;
}

void menu_destroy(menu_t *m)
{
	if (!m)
		return;
	for (size_t i = 0; i < m->size; i++)
		free(m->items[i].label);
	free(m->items);
	free(m);
}