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
#include "map.h"

void window_event(sfRenderWindow *window, sfEvent *event)
{
    while (sfRenderWindow_pollEvent(window, event)) {
        if (event->key.code == sfKeyEscape)
            sfRenderWindow_close(window);
    }
}

static void loop(sfRenderWindow *window, sfEvent *event, tile_t ***obj)
{
    float x = 0;
    float y = 0;

    window_event(window, event);
    for (int i = 0; obj[i] != NULL; i++) {
        for (int j = 0; obj[i][j] != NULL; j++) {
            x = obj[i][j]->obj->pos.x * SIZE;
            y = obj[i][j]->obj->pos.y * SIZE;
            sfRectangleShape_setPosition(obj[i][j]->obj->rect, (sfVector2f){y, x});
            sfRenderWindow_drawRectangleShape(window, obj[i][j]->obj->rect, NULL);
        }
    }
    sfRenderWindow_display(window);
    sfRenderWindow_clear(window, sfBlack);
}

void create_video_better_than_mathieu(tile_t ***obj)
{
    unsigned int width = WIDTH;
    unsigned int height = HEIGHT;
    sfVideoMode mode = {width, height, 32};
    sfEvent event;
    sfRenderWindow *window =
    sfRenderWindow_create(mode, NAME, sfResize | sfClose, NULL);
    sfRenderWindow_setFramerateLimit(window, FPS);

    while (sfRenderWindow_isOpen(window))
        loop(window, &event, obj);
    sfRenderWindow_destroy(window);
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

    if (map == NULL) {
        sfTexture_destroy(sp);
        return 84;
    }
    obj[0] = create_all_object(map, sp);
    obj[1] = NULL;
    create_video_better_than_mathieu(obj);
    free_all(map, obj[0], sp);
    return 0;
}