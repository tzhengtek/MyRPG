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
            printf("hereezrtcub\n");
        }
    }
    if (game->game_status == GAME && i == 1 && game->inputs[id].is_done == sfFalse) {printf("hereferito\n");
        game->game_status = PAUSE;
        game->inputs[id].is_done = sfTrue;
        return;}
    if (game->game_status == PAUSE && i == 1 && game->inputs[id].is_done == sfFalse) {printf("herebrother\n");
        game->game_status = GAME;
        game->inputs[id].is_done = sfTrue;
        }
}

void pause_menu(sfRenderWindow *window, game_t *game, sfEvent event)
{
    printf("here\n");
    sfRenderWindow_clear(window, sfBlack);
    for (int i = 0; i <= 2; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->bouttons.pausebouton[i]->rect, NULL);
    for (int i = 0; i <= 2; i++)
        game->bouttons.pausebouton[i]->action(game->bouttons.pausebouton[i],
        window, event, game);
    go_pause(game);
    sfRenderWindow_display(window);
}
