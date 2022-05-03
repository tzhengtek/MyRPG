/*
** EPITECH PROJECT, 2022
** option_menu
** File description:
** option_menu
*/

#include "rpg.h"
#include <stdio.h>

void option(sfRenderWindow *window, game_t *game, sfEvent event)
{
    sfRenderWindow_clear(window, sfBlack);
    for (int i = 0; game->bouttons.setingsbouton[i] != NULL; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->bouttons.setingsbouton[i]->rect, NULL);
    for (int i = 0; game->bouttons.setingsbouton[i] != NULL; i++)
        game->bouttons.setingsbouton[i]->action(game->bouttons.setingsbouton[i],
        window, game);
    printf("%.2f\n", game->music_volume);
    update_delta_time(game);
    sfRenderWindow_display(window);
}
