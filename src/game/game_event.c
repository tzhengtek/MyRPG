/*
** EPITECH PROJECT, 2022
** game_event.c
** File description:
** game_event
*/

#include "rpg.h"

void check_input(input_t *inputs, sfEvent event)
{
    for (int i = 0; inputs[i].action != null; i++) {
        if (event.type == sfEvtKeyPressed && event.key.code == inputs[i].key)
            inputs[i].pressed = sfTrue;
        if (event.type == sfEvtKeyReleased &&
        event.key.code == inputs[i].key) {
            inputs[i].pressed = sfFalse;
            inputs[i].is_done = sfFalse;
        }
    }
}

void game_event(sfRenderWindow *window, sfEvent event, game_t *game)
{
    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        check_input(game->inputs, event);
    }
}
