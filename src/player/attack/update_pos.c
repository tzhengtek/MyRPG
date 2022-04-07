/*
** EPITECH PROJECT, 2022
** update_pos.c
** File description:
** update_pos
*/

#include "rpg.h"
#include <math.h>

float get_angle(sfVector2f dir)
{
    if (dir.x > 0 && dir.y == 0)
        return 0.0;
    if (dir.x < 0 && dir.y == 0)
        return 180.0;
    if (dir.x == 0 && dir.y > 0)
        return 90.0;
    if (dir.x == 0 && dir.y < 0)
        return 270.0;
    if (dir.x > 0 && dir.y > 0)
        return 45.0;
    if (dir.x < 0 && dir.y > 0)
        return 115.0;
    if (dir.x < 0 && dir.y < 0)
        return 225.0;
    if (dir.x > 0 && dir.y < 0)
        return 315.0;
    return 0.0;
}

void update_att_range(player_t *player)
{
    player->att_range.x = player->obj->pos.x + player->hitbox.width / 2;
    player->att_range.y = player->obj->pos.y + (player->hitbox.height / 2) - 5;
}

void update_pos_slash(player_t *player, attack_t *slash)
{
    float angle = get_angle(player->last_dir) / 180 * M_PI;

    update_att_range(player);
    slash->hitbox[0].x =
        player->att_range.x + player->att_range.radius * cosf(angle);
    slash->hitbox[0].y =
        player->att_range.y + player->att_range.radius * sinf(angle);
    sfCircleShape_setPosition(slash->show[0],
            (sfVector2f){slash->hitbox[0].x - 20, slash->hitbox[0].y - 20});
}

void update_pos_pierce(player_t *player, attack_t *pierce)
{
    float angle = get_angle(player->last_dir) / 180 * M_PI;
    int x = 0;
    int y = 0;
    update_att_range(player);
    x = player->att_range.x + (player->att_range.radius * cosf(angle));
    y = player->att_range.y + (player->att_range.radius * sinf(angle));
    for (int i = 0; pierce->hitbox[i].radius != -1; i++) {
        if (player->last_dir.x != 0 && player->last_dir.y != 0) {
            pierce->hitbox[i].x = x + player->last_dir.x *
                (sqrtf(powf(6, 2) * 2) / 2 * i);
            pierce->hitbox[i].y = y + player->last_dir.y *
                (sqrtf(powf(6, 2) * 2) / 2 * i);
        } else {
            pierce->hitbox[i].x = x + player->last_dir.x * 6 * i;
            pierce->hitbox[i].y = y + player->last_dir.y * 6 * i;
        }
        pierce->hitbox[i].radius = 6;
        sfCircleShape_setPosition(pierce->show[i],
            (sfVector2f){pierce->hitbox[i].x - 6, pierce->hitbox[i].y - 6});
    }
}

void update_hitbox(game_t *game, player_t *player, sfClock *clock)
{
    if (player->attack1->state == active_hitbox)
        player->attack1->update_pos(player, player->attack1);
    if (player->attack2->state == active_hitbox)
        player->attack2->update_pos(player, player->attack2);
    if (player->attack3->state == active_hitbox)
        player->attack3->update_pos(player, player->attack3);
}
