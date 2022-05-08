/*
** EPITECH PROJECT, 2022
** create_utils.c
** File description:
** create_utils
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

tile_t ***create_object_layer(layer_t *layer)
{
    tile_t ***obj = malloc(sizeof(tile_t **) * 3);

    obj[0] = create_object_from_array(layer->map, layer->sp);
    obj[1] = create_object_from_array(layer->map_town, layer->sp);
    // obj[0] = create_object_from_array(layer->bg, layer->sp);
    // obj[1] = create_object_from_array(layer->town, layer->sp);
    obj[2] = NULL;
    return obj;
}

layer_t *create_layer(int cols, int line)
{
    layer_t *layer = malloc(sizeof(layer_t));

    layer->town = create_int_array(cols, line, -1, END_INT);
    layer->map_town = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);
    layer->colision = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, 1, END_INT);
    layer->bg = get_background(layer->town, END_INT, -1);
    layer->sp = sfTexture_createFromFile("maps/road.png", NULL);
    return layer;
}

sfVector2i *create_vector(int x, int y)
{
    sfVector2i *vec = malloc(sizeof(sfVector2i));

    vec->x = x;
    vec->y = y;
    return vec;
}

building_t **create_stock(void)
{
    building_t **stock = malloc(sizeof(building_t *) * 3);

    stock[0] = create_building("house");
    stock[1] = create_building("city_hall");
    stock[2] = NULL;
    return stock;
}

tile_t **create_object_from_array(int **array, sfTexture *sp)
{
    map_t map = {
        .map = array,
        .x = 0,
        .y = 0,
        .tmp = 0
    };

    return create_all_object(&map, sp);
}
