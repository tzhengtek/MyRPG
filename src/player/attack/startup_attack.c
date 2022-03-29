/*
** EPITECH PROJECT, 2022
** startup_attack.c
** File description:
** startup_attack
*/

#include "rpg.h"

void startup_attack(game_t *game, player_t *player, sfClock *clock)
{
    if (player->attack1->state == inactive &&
        get_time_sec(clock) - player->last_attack > 0.2 &&
        player->stamina >= 5) {
        player->attack1->state = startup;
        player->stamina -= 5;
        player->attack1->last_time = get_time_sec(clock);
    }
    if (player->attack2->state == inactive && player->attack1->state == finish
        && get_time_sec(clock) - player->attack1->last_time < 0.2 &&
        player->stamina >= 5) {
        player->attack2->state = startup;
        player->stamina -= 5;
        player->attack2->last_time = get_time_sec(clock);
    }
    if (player->attack3->state == inactive && player->attack2->state == finish
        && get_time_sec(clock) - player->attack2->last_time < 0.2 &&
        player->stamina >= 7) {
        player->attack3->state = startup;
        player->stamina -= 7;
        player->attack3->last_time = get_time_sec(clock);
    }
}
