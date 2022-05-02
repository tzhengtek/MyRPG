/*
** EPITECH PROJECT, 2022
** utils2.c
** File description:
** utils2.c
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"

void free_array(char **array)
{
    for (int i = 0; array[i] != NULL; i++)
        free(array[i]);
    free(array);
}

void free_stock_map(map_t *map)
{
    for (int i = 0; map->split[i] != NULL; i++)
        free_array(map->split[i]);
    free(map->split);
    free_array(map->array);
    free(map->map_str);
    for (int i = 0; map->map[i] != NULL; i++)
        free(map->map[i]);
    free(map->map);
    free(map);
}

void free_all(map_t *map, tile_t **obj, sfTexture *sp)
{
    free_stock_map(map);
    for (int i = 0; obj[i] != NULL; i++) {
        free_gameobject(obj[i]->obj);
        free(obj[i]);
    }
    sfTexture_destroy(sp);
    free(obj);
}

sfIntRect create_rect(int top, int left, int width, int height)
{
    sfIntRect rectangle;

    rectangle.top = top;
    rectangle.left = left;
    rectangle.width = width;
    rectangle.height = height;
    return rectangle;
}

sfVector2f create_vec(void)
{
    sfVector2f vector;

    vector.x = SIZE;
    vector.y = SIZE;
    return vector;
}
