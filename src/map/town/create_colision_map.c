/*
** EPITECH PROJECT, 2022
** create_colision_map.c
** File description:
** create_colision_map
*/

#include <stdbool.h>
#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"

static void condition_map_colision(layer_t *layer, int i, int j, bool **colision)
{
    if (layer->colision[i][j] != -1)
        colision[i][j] = true;
    else
        colision[i][j] = false;
}

bool **create_map_colision(layer_t *layer)
{
    bool **colision = malloc(sizeof(bool *) * SIZE_MAP_Y);
    linked_t *list = NULL;

    for (int i = 0; i < SIZE_MAP_Y; i++)
        colision[i] = malloc(sizeof(bool) * SIZE_MAP_X);
    for (int i = 0; layer->colision[i] != NULL; i++) {
        for (int j = 0; layer->colision[i][j] != END_INT; j++)
            condition_map_colision(layer, i, j, colision);
    }
    return colision;
}
