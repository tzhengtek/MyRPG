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
    input_t *inputs = malloc(sizeof(input_t) * 15);

    if (inputs == NULL)
        return NULL;
    inputs[0] = create_input(up, sfKeyUp);
    inputs[1] = create_input(right, sfKeyRight);
    inputs[2] = create_input(down, sfKeyDown);
    inputs[3] = create_input(left, sfKeyLeft);
    inputs[4] = create_input(attack, sfKeyA);
    inputs[5] = create_input(dodge, sfKeySpace);
    inputs[6] = create_input(keypause, sfKeyEscape);
    inputs[7] = create_input(keyinv, sfKeyI);
    inputs[8] = create_input(keycomp, sfKeyP);
    inputs[9] = create_input(keyitem1, sfKeyW);
    inputs[10] = create_input(keyitem2, sfKeyX);
    inputs[11] = create_input(keyitem3, sfKeyC);
    inputs[12] = create_input(keyitem4, sfKeyV);
    inputs[13] = create_input(interact, sfKeyE);
    inputs[14].action = null;
    return inputs;
}

int get_next_inputs(sfRenderWindow *window, input_t *input)
{
    sfEvent event;
    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtKeyPressed) {
            input->key = event.key.code;
            return 1;
        }
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
    }
    return 0;
}

void check_key_ok(game_t *game, input_t *input, sfKeyCode last)
{
    int count = 0;
    for (int i = 0; game->inputs[i].action != null; i++)
        if (input->key == game->inputs[i].key) {
            count++;
        }
    if (count >= 2) {
        input->key = last;
        return;
    }
}

void change_input(sfRenderWindow *window, game_t *game, input_t *input)
{
    float t = get_time_sec(game->clock);
    int wait = 4;
    sfKeyCode last = input->key;

    while (get_time_sec(game->clock) - t < wait) {
        if (get_next_inputs(window, input) == 1) {
            check_key_ok(game, input, last);
            return;
        }
    }
}

int get_action_id(input_t *inputs, action_t act)
{
    for (int i = 0; inputs[i].action != null; i++) {
        if (inputs[i].action == act)
            return i;
    }
    return -1;
}
