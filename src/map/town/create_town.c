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

void print_map(int **array, int line, int cols)
{
    for (int i = 0; i < line; i++) {
        for (int j = 0; j < cols; j++)
            my_printf("%d ", array[i][j]);
        my_printf("\n");
    }
}

void put_intersection_road(layer_t *layer)
{
    for (int y = 0; layer->bg[y] != NULL; y++) {
        for (int x = 0; layer->bg[y][x] != END_INT; x++)
            place_intersection_path(layer, x, y);
    }
}

int get_random_line(void)
{
    char *seed = malloc(sizeof(char));
    int random = 0;

    srand((uintptr_t)seed);
    random = rand() % (70 - 30 + 1) + 30;
    free(seed);
    return random;
}

bool **create_map_colision(layer_t *layer)
{
    bool **colision = malloc(sizeof(bool *) * SIZE_MAP_Y);
    linked_t *list = NULL;

    for (int i = 0; i < SIZE_MAP_Y; i++)
        colision[i] = malloc(sizeof(bool) * SIZE_MAP_X);
    for (int i = 0; layer->map_town[i] != NULL; i++) {
        for (int j = 0; layer->map_town[i][j] != END_INT; j++) {
            if (layer->map_town[i][j] != -1)
                colision[i][j] = true;
            else
                colision[i][j] = false;
        }
    }
    for (int i = 0; i < SIZE_MAP_Y; i++) {
        for (int j = 0; j < SIZE_MAP_X; j++) {
            if (colision[i][j] == true)
                my_printf("1 ");
            else
                my_printf("0 ");
        }
        my_printf("\n");
    }
    return colision;
}

game_map_t *create_game_map(layer_t *layer)
{
    game_map_t *game_map = malloc(sizeof(game_map_t));

    game_map->obj = create_object_layer(layer);
    game_map->sp = sfTexture_copy(layer->sp);
    game_map->colision = create_map_colision(layer);
    return game_map;
}

layer_t *generate_town(int line, int cols, int **colision)
{
    building_t **stock = create_stock();
    sfVector2i *center = get_center_town(line, cols);
    layer_t *layer = create_layer(cols, line);
    sfVector2i **list = NULL;

    layer->town[center->y][center->x] = 1;
    list = get_center_building(layer, center, stock);
    place_building(stock, layer, list, colision);
    put_intersection_road(layer);
    free_town(center, stock, list);
    return layer;
}

game_map_t *generate_map(void)
{
    int line = 0;
    int cols = 0;
    layer_t *town = NULL;
    layer_t *map = malloc(sizeof(layer_t));
    game_map_t *game_map = NULL;

    map->map = get_map_perlin_noise();
    map->map_town = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);
    map->colision = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, 1, END_INT);
    map->sp = sfTexture_createFromFile("maps/road.png", NULL);

    for (int i = 0; i < 3; i++) {
        line = get_random_line();
        cols = rand() % (line - (line - 5) + 1) + (line - 5);
        town = generate_town(line, cols, map->colision);
        put_different_layer(map, town, line, cols);
        free_layer(town);
    }
    game_map = create_game_map(map);
    free_array_int(map->map);
    free_array_int(map->map_town);
    free_array_int(map->colision);
    // sfTexture_destroy(map->sp);
    free(map);
    // create_video_better_than_mathieu(game_map->obj);
    return game_map;
}
