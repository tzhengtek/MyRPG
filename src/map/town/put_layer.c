/*
** EPITECH PROJECT, 2022
** put_layer.c
** File description:
** put_layer
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"

static void condition_put_layer
(sfVector2i pos_src, sfVector2i pos, int **src, int **dest)
{
    if (src[pos_src.x][pos_src.y] != -1)
        dest[pos_src.x + pos.x][pos_src.y + pos.y] = src[pos_src.x][pos_src.y];
}

static void put_layer(int **dest, int **src, sfVector2i pos, int limit)
{
    for (int i = 0; src[i] != NULL; i++) {
        for (int j = 0; src[i][j] != limit; j++)
            condition_put_layer((sfVector2i) {i, j}, pos, src, dest);
    }
}

void put_different_layer(layer_t *map, layer_t *town, int line, int cols)
{
    sfVector2i pos;
    linked_t *list = place_random_pos_building(map->map_town, (sfVector2i) {line + 10, cols + 10});
    int size = my_list_size(list);
    int random = (rand() % size) + 1;
    linked_t *tmp = list;

    for (int i = 0; i < random - 1; i++)
        tmp = tmp->next;
    pos = (sfVector2i) {tmp->y, tmp->x};
    put_layer(map->colision, town->colision, pos, END_INT);
    put_layer(map->map_town, town->town, pos, END_INT);
    put_layer(map->map, town->bg, pos, END_INT);
    my_freelist(list);
}
