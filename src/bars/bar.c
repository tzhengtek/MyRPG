/*
** EPITECH PROJECT, 2022
** hp_bar.c
** File description:
** hp_bar
*/

#include "rpg.h"
#include <stdlib.h>

bar_t *create_bar
(sfVector2f pos, sfVector2f size, sfColor over, sfColor under)
{
    bar_t *bar = malloc(sizeof(bar_t));

    bar->pos = pos;
    bar->under = sfRectangleShape_create();
    sfRectangleShape_setPosition(bar->under, bar->pos);
    sfRectangleShape_setSize(bar->under, size);
    sfRectangleShape_setFillColor(bar->under, under);
    bar->over = sfRectangleShape_create();
    sfRectangleShape_setPosition(bar->over, bar->pos);
    sfRectangleShape_setSize(bar->over, size);
    sfRectangleShape_setFillColor(bar->over, over);
    return bar;
}

void apply_bar(game_t *game, bar_t *bar, sfRenderWindow *window)
{
    sfVector2f cam_pos = sfView_getCenter(game->view);
    sfVector2f pos = {(bar->pos.x - 1280 / 2) + cam_pos.x,
                        (bar->pos.y - 720 / 2) + cam_pos.y};

    sfRectangleShape_setPosition(bar->over, pos);
    sfRectangleShape_setPosition(bar->under, pos);
    sfRenderWindow_drawRectangleShape(window, bar->under, NULL);
    sfRenderWindow_drawRectangleShape(window, bar->over, NULL);
}

void update_bar(bar_t *bar, float current, float max)
{
    sfVector2f size_max = sfRectangleShape_getSize(bar->under);
    int percent = (100 * current) / max;
    float new_size = (percent * size_max.x) / 100;

    sfRectangleShape_setSize
        (bar->over, (sfVector2f){new_size, size_max.y});
}

void free_bar(bar_t *bar)
{
    sfRectangleShape_destroy(bar->under);
    sfRectangleShape_destroy(bar->over);
    free(bar);
}
