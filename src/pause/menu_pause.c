/*
** EPITECH PROJECT, 2022
** pause
** File description:
** menu_pause
*/

#include "rpg.h"
#include <stdio.h>

void go_pause(game_t *game)
{
    int i = 0;
    int id = 0;
    for (int j = 0; game->inputs[j].action != null; j++) {
        if (game->inputs[j].action == keypause
        && game->inputs[j].pressed == sfTrue) {
            i = 1;
            id = j;
        }
    }
    if (game->game_status == GAME && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = PAUSE;
        game->inputs[id].is_done = sfTrue;
        return;
    }
    if (game->game_status == PAUSE && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = GAME;
        game->inputs[id].is_done = sfTrue;
    }
}

void pause_menu(sfRenderWindow *window, game_t *game, sfEvent event)
{
    sfRenderWindow_clear(window, sfBlack);
    for (int i = 0; game->bouttons.pausebouton[i] != NULL; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->bouttons.pausebouton[i]->rect, NULL);
    for (int i = 0; game->bouttons.pausebouton[i] != NULL; i++)
        game->bouttons.pausebouton[i]->action(game->bouttons.pausebouton[i],
        window, event, game);
    go_pause(game);
    sfRenderWindow_display(window);
}
