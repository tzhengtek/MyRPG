/*
** EPITECH PROJECT, 2022
** player.c
** File description:
** player
*/

#include "rpg.h"
#include <stdlib.h>

void create_stats(player_t *player)
{
    player->hitbox = (sfIntRect){0, 0, 40, 40};
    player->dtime = 0;
    player->obj->pos = (sfVector2f){400, 400};
    player->obj->vel = (sfVector2f){0, 0};
    player->last_dir = (sfVector2f){1, 0};
    player->hp = 10;
    player->shield = 0;
    player->speed = 4;
    player->dodge_speed = 20;
    player->last_time = 0;
    player->last_dodge = 0;
    player->invincible = sfFalse;
    player->invincible_dur = 0.2;
    player->stamina = 100;
    player->dodge =
        (dodge_t){0.4, 0, (sfVector2f){0, 0}, sfFalse, 30};
    player->last_action = 0;
    player->max_stamina = 100;
    player->last_attack = 0;
}

void create_lvl(player_t *player)
{
    player->levl.lvl = 0;
    player->levl.xp = 0;
    player->levl.ptc = 45;
    player->levl.max_xp = 100;
}

player_t *create_player(void)
{
    player_t *player = malloc(sizeof(player_t));

    if (player == NULL)
        return NULL;
    player->obj = create_gameobject();
    create_stats(player);
    sfRectangleShape_setSize(player->obj->rect, (sfVector2f){40, 40});
    sfRectangleShape_setFillColor(player->obj->rect, sfRed);
    sfRectangleShape_setPosition(player->obj->rect, player->obj->pos);
    create_lvl(player);
    player->move = move_player;
    player->stamina_bar =
        create_bar((sfVector2f){10, 10}, (sfVector2f){100, 20},
                    (sfColor){55, 150, 50, 255}, (sfColor){0, 0, 0, 100});
    create_attacks(player);
    return player;
}

void free_player(player_t *player)
{
    free_gameobject(player->obj);
    free_bar(player->stamina_bar);
    free_attack(player->attack1);
    free_attack(player->attack2);
    free_attack(player->attack3);
    free(player);
    return;
}
