/*
** EPITECH PROJECT, 2022
** update_player2.c
** File description:
** update_player2
*/

#include "rpg.h"

void update_player_hitbox(player_t *player)
{
    player->hitbox.left = player->obj->pos.x + MOVE_HITBOX.x;
    player->hitbox.top = player->obj->pos.y + MOVE_HITBOX.y;
    player->legs.left = player->obj->pos.x + MOVE_HITBOX.x;
    player->legs.top = player->obj->pos.y + MOVE_HITBOX.y + 35;
}

void update_velocity(player_t *player)
{
    if (fabs(player->obj->vel.x) <= 0.005)
        player->obj->vel.x = 0;
    if (fabs(player->obj->vel.y) <= 0.005)
        player->obj->vel.y = 0;
}
