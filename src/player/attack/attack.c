/*
** EPITECH PROJECT, 2022
** attack.c
** File description:
** attack
*/

#include "rpg.h"

sfBool is_attack_pressed(input_t *inputs)
{
    for (int i = 0; inputs[i].action != null; i++) {
        if (inputs[i].action == attack && inputs[i].pressed == sfTrue)
            return sfTrue;
    }
    return sfFalse;
}

void player_attack(game_t *game, player_t *player, sfClock *clock)
{
    sfBool is_attack = is_attack_pressed(game->inputs);

    if (is_attack == sfTrue)
        startup_attack(game, player, clock);
    update_attack(game, player, clock);
    update_hitbox(game, player, clock);
    is_reset_attacks(player, clock);
    // check_hitbox
    if (player->attack1->state != inactive) {
        player->last_attack = get_time_sec(clock);
        player->last_action = get_time_sec(clock);
    }
}
