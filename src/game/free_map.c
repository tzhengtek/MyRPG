/*
** EPITECH PROJECT, 2022
** free_map.c
** File description:
** free_map
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

void free_game_map(game_map_t *game_map)
{
    for (int i = 0; i < 2; i++) {
        sfRectangleShape_destroy(game_map->pnj[i].obj->rect);
        free(game_map->pnj[i].obj);
    }
    free(game_map->pnj);
    sfTexture_destroy(game_map->sp);
    free_object(game_map->obj);
    for (int i = 0; i < SIZE_MAP_Y + (2 * LIMIT_Y); i++)
        free(game_map->final_colision[i]);
    free(game_map->final_colision);
    free(game_map);
}
