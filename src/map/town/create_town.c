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

static void free_layer_map(layer_t *layer, game_map_t *game)
{
    free_array_int(layer->map);
    free_array_int(layer->map_town);
    free_array_int(layer->colision);
    free_array_int(layer->final_town);
    free_array_int(layer->final_map);
    for (int i = 0; i < SIZE_MAP_Y; i++)
        free(game->colision[i]);
    free(game->colision);
    free(layer);
}

static void create_game_map(layer_t *layer, game_map_t *game)
{
    sfVector2i size = {SIZE_MAP_X + (2 * LIMIT_X), SIZE_MAP_Y + (2 * LIMIT_Y)};
    sfVector2i border = {LIMIT_X, LIMIT_Y};
    sfVector2i map_size = {SIZE_MAP_X, SIZE_MAP_Y};

    put_array_in_array(layer->final_map, layer->map, border, END_INT);
    put_array_in_array(layer->final_town, layer->map_town, border, END_INT);
    put_border_final_map(layer->final_map, END_INT, size);
    game->obj = create_object_layer(layer);
    game->colision = create_map_colision(layer);
    put_bool_in_bool(game->final_colision, game->colision, border, map_size);
    put_border_colision(game->final_colision, size);
    put_pnj_in_map(layer->final_town, game);
    free_layer_map(layer, game);
}

layer_t *generate_town(int line, int cols)
{
    building_t **stock = create_stock();
    sfVector2i *center = get_center_town(line, cols);
    layer_t *layer = create_layer(cols, line);
    int *select = get_select_center_building(stock);
    sfVector2i **list = get_center_building(layer, center, stock, select);

    place_building(stock, layer, list);
    put_intersection_road(layer);
    replace_center_background(select, stock, center, layer->bg);
    free_town(center, stock, list);
    free(select);
    return layer;
}

layer_t *create_layer_save(game_map_t *game_map)
{
    layer_t *map = malloc(sizeof(layer_t));
    char *seed = malloc(sizeof(char));
    int size_x = 0;
    int size_y = 0;

    srand((uintptr_t)seed);
    game_map->sp = sfTexture_createFromFile
    ("assets/textures/spritesheet.png", NULL);
    map->map = get_map_perlin_noise();
    map->map_town = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);
    map->colision = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);
    size_x = SIZE_MAP_X + (2 * LIMIT_X);
    size_y = SIZE_MAP_Y + (2 * LIMIT_Y);
    map->final_town = create_int_array(size_x, size_y, -1, END_INT);
    map->final_map = create_int_array(size_x, size_y, -1, END_INT);
    game_map->final_colision = create_bool_array(size_x, size_y, true);
    map->sp = game_map->sp;
    free(seed);
    return map;
}

game_map_t *generate_map(void)
{
    int line = 0;
    int cols = 0;
    layer_t *town = NULL;
    game_map_t *game_map = malloc(sizeof(game_map_t));
    layer_t *map = create_layer_save(game_map);

    for (int i = 0; i < NB_TOWN; i++) {
        line = rand() % (70 - 30 + 1) + 30;
        cols = rand() % (line - (line - 5) + 1) + (line - 5);
        town = generate_town(line, cols);
        put_different_layer(map, town, line, cols);
        free_layer(town);
    }
    create_game_map(map, game_map);
    return game_map;
}
