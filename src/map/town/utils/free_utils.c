/*
** EPITECH PROJECT, 2022
** free_town_utils.c
** File description:
** free_town_utils
*/

#include <stdlib.h>
#include "map.h"
#include "my.h"

void free_building(building_t *building)
{
    for (int i = 0; building->building[i] != NULL; i++) {
        for (int j = 0; building->building[i][j] != NULL; j++)
            free(building->building[i][j]);
        free(building->building[i]);
    }
    free(building->size);
    free(building->building);
    free(building);
}

void free_array_int(int **map)
{
    for (int i = 0; map[i] != NULL; i++)
        free(map[i]);
    free(map);
}

void free_layer(layer_t *layer)
{
    free_array_int(layer->town);
    free_array_int(layer->bg);
    free_array_int(layer->map_town);
    free_array_int(layer->map);
    free_array_int(layer->colision);
}

void free_town
(sfVector2i *center, layer_t *layer, building_t **stock, sfVector2i **list)
{
    free_layer(layer);
    free(center);
    free(layer);
    for (int i = 0; stock[i] != NULL; i++)
        free_building(stock[i]);
    free(stock);
    for (int i = 0; list[i] != NULL; i++)
        free(list[i]);
    free(list);
    // sfTexture_destroy(layer->sp);
}

void free_object(tile_t ***obj)
{
    for (int i = 0; obj[i] != NULL; i++) {
        for (int j = 0; obj[i][j] != NULL; j++) {
            free_gameobject(obj[i][j]->obj);
            free(obj[i][j]);
        }
        free(obj[i]);
    }
    free(obj);
}
