/*
** EPITECH PROJECT, 2022
** create_stats.c
** File description:
** create_stats
*/

#include "rpg.h"

void create_other_stats(player_t *player)
{
    player->last_dodge = 0;
    player->invincible = sfFalse;
    player->invincible_dur = 0.2;
    player->stamina = 100;
    player->dodge =
        (dodge_t){0.4, 0, (sfVector2f){0, 0}, sfFalse, 30};
    player->last_action = 0;
    player->max_stamina = 100;
    player->last_attack = 0;
    player->time_hit = 0;
}

void create_bars(player_t *player)
{
    player->hp_bar =
        create_bar((sfVector2f){10, 10}, (sfVector2f){100, 20},
                    (sfColor){205, 25, 25, 255}, (sfColor){0, 0, 0, 100});
    player->stamina_bar =
        create_bar((sfVector2f){10, 40}, (sfVector2f){100, 20},
                    (sfColor){55, 150, 50, 255}, (sfColor){0, 0, 0, 100});
}

void create_stats(player_t *player)
{
    player->dtime = 0;
    player->obj->pos = (sfVector2f){900, 900};
    player->hitbox = (sfIntRect){player->obj->pos.x + MOVE_HITBOX.x,
        player->obj->pos.y + MOVE_HITBOX.y, PLAYER_HITBOX.x, PLAYER_HITBOX.y};
    player->legs = (sfIntRect){player->obj->pos.x + MOVE_HITBOX.x,
                                player->obj->pos.y + MOVE_HITBOX.y + 35,
                                PLAYER_HITBOX.x, PLAYER_HITBOX.y - 35};
    player->obj->vel = (sfVector2f){0, 0};
    player->last_dir = (sfVector2f){1, 0};
    player->hp = P_MAX_HP;
    player->shield = 0;
    player->speed = 4;
    player->dodge_speed = 20;
    player->last_time = 0;
    create_other_stats(player);
    create_bars(player);
}
