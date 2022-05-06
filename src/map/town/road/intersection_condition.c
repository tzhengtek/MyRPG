/*
** EPITECH PROJECT, 2022
** intersection_conditipon.c
** File description:
** intersection_condition
*/

#include "macro_layer.h"
#include "map.h"

void put_intersection_road(layer_t *layer)
{
    for (int y = 0; layer->bg[y] != NULL; y++) {
        for (int x = 0; layer->bg[y][x] != END_INT; x++)
            place_intersection_path(layer, x, y);
    }
}
