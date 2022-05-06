/*
** EPITECH PROJECT, 2022
** generate_town.c
** File description:
** generate_town
*/

#include <stdint.h>
#include <stdlib.h>
#include <dirent.h>
#include <SFML/System/Export.h>
#include "map.h"
#include "my.h"
#include "macro_layer.h"

void create_game_map(layer_t *layer, game_map_t *game_map)
{
    game_map->obj = create_object_layer(layer);
    game_map->colision = create_map_colision(layer);
    sfTexture_destroy(layer->sp);
    free_array_int(layer->map);
    free_array_int(layer->map_town);
    free_array_int(layer->colision);
    free(layer);
}

layer_t *generate_town(int line, int cols)
{
    building_t **stock = create_stock();
    sfVector2i *center = get_center_town(line, cols);
    layer_t *layer = create_layer(cols, line);
    sfVector2i **list = NULL;

    layer->town[center->y][center->x] = 1;
    list = get_center_building(layer, center, stock);
    place_building(stock, layer, list);
    put_intersection_road(layer);
    free_town(center, stock, list);
    return layer;
}

layer_t *create_layer_save(game_map_t *game_map)
{
    layer_t *map = malloc(sizeof(layer_t));
    char *seed = malloc(sizeof(char));

    srand((uintptr_t)seed);
    map->map = get_map_perlin_noise();
    map->map_town = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);
    map->colision = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);
    map->sp = sfTexture_copy(game_map->sp);
    free(seed);
    return map;
}

game_map_t *generate_map(void)
{
    int line = 0;
    int cols = 0;
    layer_t *town = NULL;
    game_map_t *game_map = malloc(sizeof(game_map_t));
    game_map->sp = sfTexture_createFromFile("maps/road.png", NULL);
    layer_t *map = create_layer_save(game_map);

    for (int i = 0; i < 3; i++) {
        line = rand() % (70 - 30 + 1) + 30;
        cols = rand() % (line - (line - 5) + 1) + (line - 5);
        town = generate_town(line, cols);
        put_different_layer(map, town, line, cols);
        free_layer(town);
    }
    create_game_map(map, game_map);
    return game_map;
}
