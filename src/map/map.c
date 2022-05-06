/*
** EPITECH PROJECT, 2022
** map.c
** File description:
** map
*/

#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include "my.h"
#include "macro_layer.h"
#include "map.h"

void draw_layer(tile_t **obj, sfRenderWindow *window, game_t *game)
{
    float x = 0;
    float y = 0;
    sfVector2f pos = sfView_getCenter(game->view);
    sfIntRect rectangle =
    {pos.x - (WIDTH / 2), pos.y - (HEIGHT / 2), WIDTH, HEIGHT};
    pos.x -= (WIDTH / 2);
    pos.y -= (HEIGHT / 2);
    sfIntRect rect;

    for (int j = 0; obj[j] != NULL; j++) {
        x = obj[j]->obj->pos.x * SIZE;
        y = obj[j]->obj->pos.y * SIZE;
        rect = (sfIntRect) {x, y, SIZE, SIZE};
        if (collide_rects(pos, rectangle, (sfVector2f) {x, y}, rect) == sfTrue) {
            sfRectangleShape_setPosition(obj[j]->obj->rect, (sfVector2f){x, y});
            sfRenderWindow_drawRectangleShape(window, obj[j]->obj->rect, NULL);
        }
    }
}

map_t *get_csv(char *filepath)
{
    map_t *map = create_map();

    if (map == NULL)
        return NULL;
    map->map_str = get_map(filepath);
    if (map->map_str == NULL) {
        free(map);
        return NULL;
    }
    map->array = str_to_array(map->map_str, "\n");
    map->split = return_big_map(map->array);
    map->map = create_map_int(map->split);
    return map;
}

int get_map_from_csv(char *filepath)
{
    tile_t ***obj = malloc(sizeof(tile_t **) * 2);
    sfTexture *sp = sfTexture_createFromFile("maps/1_terrain.png", NULL);
    map_t *map = get_csv(filepath);

    if (map == NULL || obj == NULL) {
        sfTexture_destroy(sp);
        return 84;
    }
    obj[0] = create_all_object(map, sp);
    obj[1] = NULL;
    create_video_better_than_mathieu(obj);
    free_all(map, obj[0], sp);
    return 0;
}
