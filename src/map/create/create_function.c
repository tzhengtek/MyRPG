/*
** EPITECH PROJECT, 2022
** create_function.c
** File description:
** create_function
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

map_t *create_map(void)
{
    map_t *map = malloc(sizeof(map_t));

    map->map = NULL;
    map->split = NULL;
    map->array = NULL;
    map->map_str = NULL;
    map->x = 0;
    map->y = 0;
    map->tmp = 0;
    return map;
}

static void create_object_condition(map_t *map, tile_t **obj, sfTexture *sp)
{
    if (map->map[map->y][map->x] != -1) {
        obj[map->tmp]->obj = create_gameobject();
        obj[map->tmp]->obj->pos.y = map->y;
        obj[map->tmp]->obj->pos.x = map->x;
        obj[map->tmp]->id = map->map[map->y][map->x];
        get_rect_from_spritesheet(obj, map, sp);
        map->tmp++;
    }
}

tile_t **create_all_object(map_t *map, sfTexture *sp)
{
    int count = count_nb_object(map->map);
    tile_t **obj = malloc(sizeof(tile_t *) * (count + 1));

    for (int i = 0; i < count; i++)
        obj[i] = malloc(sizeof(gameobject_t));
    for (map->y = 0; map->map[map->y] != NULL; map->y++) {
        for (map->x = 0; map->map[map->y][map->x] != END_INT; map->x++)
            create_object_condition(map, obj, sp);
    }
    obj[map->tmp] = NULL;
    return obj;
}
