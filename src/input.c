/*
** EPITECH PROJECT, 2022
** input.c
** File description:
** input
*/

#include "rpg.h"
#include <stdlib.h>

input_t create_input(action_t action, sfKeyCode key)
{
    input_t input;

    input.action = action;
    input.key = key;
    input.pressed = sfFalse;
    input.is_done = sfFalse;
    return input;
}

input_t *create_inputs(void)
{
    input_t *inputs = malloc(sizeof(input_t) * 8);

    if (inputs == NULL)
        return NULL;
    inputs[0] = create_input(up, sfKeyUp);
    inputs[1] = create_input(right, sfKeyRight);
    inputs[2] = create_input(down, sfKeyDown);
    inputs[3] = create_input(left, sfKeyLeft);
    inputs[4] = create_input(attack, sfKeyA);
    inputs[5] = create_input(dodge, sfKeySpace);
    inputs[6] = create_input(keypause, sfKeyEscape);
    inputs[7].action = null;
    return inputs;
}

void change_input(sfRenderWindow *window, game_t *game, input_t *input)
{
    sfEvent event;
    float t = get_time_sec(game->clock);
    int wait = 7;

    while (get_time_sec(game->clock) - t < wait) {
        while (sfRenderWindow_pollEvent(window, &event)) {
            if (event.type == sfEvtKeyPressed) {
                input->key = event.key.code;
                return;
            }
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
        }
    }
}
