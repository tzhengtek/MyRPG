/*
** EPITECH PROJECT, 2022
** reset_attacks.c
** File description:
** reset_attacks
*/

#include "rpg.h"

void reset_attacks(player_t *player)
{
    player->attack1->state = inactive;
    player->attack2->state = inactive;
    player->attack3->state = inactive;
    for (int i = 0; player->attack1->enemy_att[i] != -2; i++) {
        player->attack1->enemy_att[i] = -1;
        player->attack2->enemy_att[i] = -1;
        player->attack3->enemy_att[i] = -1;
    }
    player->attack1->is_played = sfFalse;
    player->attack2->is_played = sfFalse;
    player->attack3->is_played = sfFalse;
}

void is_reset_attacks(player_t *player, sfClock *clock)
{
    if (player->attack2->state == inactive && player->attack1->state == finish
        && get_time_sec(clock) - player->attack1->last_time > 0.15)
        reset_attacks(player);
    if (player->attack3->state == inactive && player->attack2->state == finish
        && get_time_sec(clock) - player->attack2->last_time > 0.15)
        reset_attacks(player);
    if (player->attack3->state == finish)
        reset_attacks(player);
}
