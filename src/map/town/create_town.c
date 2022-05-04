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

void create_window_building(layer_t *layer)
{
    tile_t ***obj = create_object_layer(layer);

    free_layer(layer);
    create_video_better_than_mathieu(obj);
    free_object(obj);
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
    random = rand() % (100 - 50 + 1) + 50;
    free(seed);
    return random;
}

void generate_town(void)
{
    int line = get_random_line();
    // int cols = rand() % (line - (line - 5) + 1) + (line - 5);
    line = 44;
    int cols = 80;
    building_t **stock = create_stock();
    layer_t *layer = create_layer(cols, line);
    sfVector2i *center = get_center_town(line, cols);
    sfVector2i **list = NULL;

    if (layer->town == NULL || center == NULL)
        return;
    layer->town[center->y][center->x] = 1;
    list = get_center_building(layer, center, stock);
    place_building(stock, layer, list);
    put_intersection_road(layer);
    put_different_layer(layer, line, cols);
    create_window_building(layer);
    free_town(center, layer, stock, list);
}
