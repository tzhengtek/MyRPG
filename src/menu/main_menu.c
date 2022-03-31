/*
** EPITECH PROJECT, 2022
** main_menu.c
** File description:
** main_menu
*/

#include "rpg.h"

void main_menu(sfRenderWindow *window, game_t *game)
{
    sfRenderWindow_clear(window, sfBlack);
    sfRenderWindow_drawRectangleShape(window, game->bouttons.startbouton[0]->rect, NULL);
    sfRenderWindow_display(window);
}
