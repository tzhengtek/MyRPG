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
    for (int i = pos.y + 2; i < pos.y + size_y; i++) {
        for (int j = pos.x; j < pos.x + size_x; j++)
            layer->colision[i][j] = true;
    }
}

sfVector2i **get_center_building
(layer_t *layer, sfVector2i *center, building_t **stock, int *select)
{
    sfVector2i **list = NULL;

    put_center_building(select, layer, center, stock);
    put_center_background(select, layer->bg, center, stock);
    list = get_center_building_path(stock, center, select);
    return list;
}
