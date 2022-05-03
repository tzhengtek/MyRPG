/*
** EPITECH PROJECT, 2022
** main_menu.c
** File description:
** main_menu
*/

#include "rpg.h"

void main_menu(sfRenderWindow *window, game_t *game, sfEvent event)
{
    sfRenderWindow_clear(window, sfBlack);
    for (int i = 0; game->bouttons.startbouton[i] != NULL; i++) {
        sfRenderWindow_drawRectangleShape(window,
        game->bouttons.startbouton[i]->rect, NULL);
        game->bouttons.startbouton[i]->action(game->bouttons.startbouton[i],
        window, game);
        game->bouttons.startbouton[i]->update(game->bouttons.startbouton[i],
        window);
    }
    update_delta_time(game);
    sfRenderWindow_display(window);
}
