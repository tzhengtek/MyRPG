/*
** EPITECH PROJECT, 2022
** put_layer.c
** File description:
** put_layer
*/

#include <stdlib.h>
#include "map.h"

static void condition_put_layer
(sfVector2i pos_src, sfVector2i pos, int **src, int **dest)
{
    if (src[pos_src.x][pos_src.y] != -1)
        dest[pos_src.x + pos.y][pos_src.y + pos.x] = src[pos_src.x][pos_src.y];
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
    int size_x = nb_line_int(layer->map);
    int size_y = my_strlen_int(layer->map[0], -2);
    sfVector2i pos;
    int select[2];

    layer->map_town = create_int_array(size_x, size_y, -1, -2);
    select[0] = rand() % (size_x - line);
    select[1] = rand() % (size_y - cols);
    pos = (sfVector2i) {select[0], select[1]};
    put_layer(layer->map_town, layer->town, pos, -2);
    put_layer(layer->map, layer->bg, pos, -2);
}
