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

void put_different_layer(layer_t *layer, int line, int cols)
{
    sfVector2i pos;
    int select[2];

    layer->map_town = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);
    select[0] = rand() % (SIZE_MAP_X - line);
    select[1] = rand() % (SIZE_MAP_Y - cols);
    pos = (sfVector2i) {select[0], select[1]};
    put_layer(layer->map_town, layer->town, pos, END_INT);
    put_layer(layer->map, layer->bg, pos, END_INT);
}
