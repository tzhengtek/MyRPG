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

void loop(sfRenderWindow *window, sfEvent *event, tile_t **obj)
{
    float x = 0;
    float y = 0;

    window_event(window, event);
    for (int i = 0; obj[i] != NULL; i++) {
        x = obj[i]->obj->pos.x * SIZE;
        y = obj[i]->obj->pos.y * SIZE;
        sfRectangleShape_setPosition(obj[i]->obj->rect, (sfVector2f){y, x});
        sfRenderWindow_drawRectangleShape(window, obj[i]->obj->rect, NULL);
    }
    sfRenderWindow_display(window);
    sfRenderWindow_clear(window, sfBlack);
}

void create_video_better_than_mathieu(tile_t **obj)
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

void get_csv(char *filepath)
{
    map_t map = create_map();
    tile_t **obj = NULL;
    sfTexture *sp = sfTexture_createFromFile("maps/1_terrain.png", NULL);

    map.map_str = get_map(filepath);
    map.array = str_to_array(map.map_str, "\n");
    map.split = return_big_map(map.array);
    map.map = create_map_int(map.split);
    obj = create_all_object(&map, sp);
    create_video_better_than_mathieu(obj);
    free_all(map, obj, sp);
}
