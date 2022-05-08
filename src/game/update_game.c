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

void player_hit(game_t *game, player_t *player, enemy_t **enemies)
{
    sfVector2f pos = {player->hitbox.left, player->hitbox.top};

    for (int i = 0; enemies[i] != NULL; i++) {
        if (enemies[i]->hp > 0 &&
            player->invincible == sfFalse &&
            collide_rects(pos, player->hitbox,
                    enemies[i]->obj->pos, enemies[i]->hitbox) == sfTrue) {
            player->invincible = sfTrue;
            player->time_hit = get_time_sec(game->clock);
            printf("HIT\n");
        }
    }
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
    for (int i = 0; game->enemies[i] != NULL; i++) {
        game->enemies[i]->update(game, game->enemies[i]);
    }
    player_hit(game, game->player, game->enemies);
    if (game->player->invincible == sfTrue &&
        game->player->dodge.is_dodge == sfFalse &&
        get_time_sec(game->clock) - game->player->time_hit > 1)
        game->player->invincible = sfFalse;
    // printf("%f, %f\n", game->player->obj->pos.x, game->player->obj->pos.y);
    // printf("%f\n", game->player->stamina);
}
