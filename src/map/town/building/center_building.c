/*
** EPITECH PROJECT, 2022
** center_building.c
** File description:
** center_building
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

static void put_center_building
(int *select, layer_t *layer, sfVector2i *center, building_t **stock)
{
    int size_x = stock[select[0]]->size[select[1]].x;
    int size_y = stock[select[0]]->size[select[1]].y;
    sfVector2i pos = {center->x - (size_x / 2), center->y - (size_y / 2)};

    put_array_in_array
        (layer->town, stock[select[0]]->building[select[1]],pos, END_INT);
    put_border_building(pos, (sfVector2i) {size_x, size_y}, layer->bg);
}

sfVector2i **get_center_building
(layer_t *layer, sfVector2i *center, building_t **stock)
{
    int i = 0;
    int *select = malloc(sizeof(int) * 2);
    sfVector2i **list = NULL;

    select[0] = 1;
    for (; stock[select[0]]->building[i] != NULL; i++);
    select[1] = rand() % i;
    put_center_building(select, layer, center, stock);
    put_center_background(select, layer->bg, center, stock);
    list = get_center_building_path(stock, center, select);
    free(select);
    return list;
}
