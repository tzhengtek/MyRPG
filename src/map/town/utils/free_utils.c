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

void free_town(sfVector2i *center, layer_t *layer, building_t **stock)
{
    free(center);
    for (int i = 0; layer->town[i] != NULL; i++)
        free(layer->town[i]);
    free(layer->town);
    for (int i = 0; layer->bg[i] != NULL; i++)
        free(layer->bg[i]);
    free(layer->bg);
    for (int i = 0; stock[i] != NULL; i++)
        free_building(stock[i]);
    free(stock);
    free(layer);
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
