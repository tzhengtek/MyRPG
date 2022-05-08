/*
** EPITECH PROJECT, 2022
** go_comp.c
** File description:
** go_comp
*/

#include "rpg.h"

void change_status(game_t *game, sfRenderWindow *window, int i, int id)
{
    if (game->game_status == GAME && i == 1
    && game->inputs[id].is_done == sfFalse) {
        game->game_status = COMP;
        sfView_setCenter(game->view, (sfVector2f){1280 / 2, 720 / 2});
        sfRenderWindow_setView(window, game->view);
        game->inputs[id].is_done = sfTrue;
        return;
    }
    if (game->game_status == COMP && i == 1
    && game->inputs[id].is_done == sfFalse) {
        game->game_status = GAME;
        game->inputs[id].is_done = sfTrue;
    }
}

void go_comp(game_t *game, sfRenderWindow *window)
{
    int i = 0;
    int id = 0;

    for (int j = 0; game->inputs[j].action != null; j++) {
        if (game->inputs[j].action == keycomp
        && game->inputs[j].pressed == sfTrue) {
            i = 1;
            id = j;
        }
    }
    change_status(game, window, i, id);
}
