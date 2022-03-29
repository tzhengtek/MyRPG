/*
** EPITECH PROJECT, 2022
** window.c
** File description:
** window
*/

#include "rpg.h"

int create_window(void)
{
    unsigned int width = WIDTH;
    unsigned int height = HEIGHT;

    sfVideoMode mode = {width, height, 32};
    sfEvent event;
    sfRenderWindow *window =
    sfRenderWindow_create(mode, NAME, sfResize | sfClose, NULL);

    sfRenderWindow_setFramerateLimit(window, FPS);

    game_loop(window, event);

    sfRenderWindow_destroy(window);
    return 0;
}
