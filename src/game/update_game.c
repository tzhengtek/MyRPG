/*
** EPITECH PROJECT, 2022
** update_game.c
** File description:
** update_game
*/

#include "rpg.h"
#include "my.h"
#include <stdio.h>

void print_state(input_t input, char *name)
{
    if (input.pressed == sfTrue)
        my_printf("%s=True    ", name);
    if (input.pressed == sfFalse)
        my_printf("%s=False    ", name);
}

void print_input(input_t input)
{
    if (input.action == up)
        print_state(input, "UP");
    if (input.action == down)
        print_state(input, "DOWN");
    if (input.action == left)
        print_state(input, "LEFT");
    if (input.action == right)
        print_state(input, "RIGHT");
    if (input.action == attack)
        print_state(input, "ATTACK");
    if (input.action == dodge)
        print_state(input, "DODGE");
}

void update_game(game_t *game)
{
    // for (int i = 0; game->inputs[i].action != null; i++) {
    //     print_input(game->inputs[i]);
    // }
    // my_printf("\n");
    update_player(game);
    sfRectangleShape_setPosition
        (game->player->obj->rect, game->player->obj->pos);
    // printf("%f, %f\n", game->player->obj->pos.x, game->player->obj->pos.y);
    // printf("%f\n", game->player->stamina);
}
