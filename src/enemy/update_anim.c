/*
** EPITECH PROJECT, 2022
** update_anim.c
** File description:
** update_anim
*/

#include "enemy_anim.h"
#include "rpg.h"

void update_enemy_anim(game_t *game, enemy_t *enemy)
{
    int offset = sfRectangleShape_getTextureRect(enemy->obj->rect).left;
    sfIntRect new;

    if (get_time_sec(game->clock) - enemy->last_time > ENEMY_UPDATE) {
        if (enemy->obj->vel.x >= 0) {
            new = ENEMY_RIGHT;
        } else {
            new = ENEMY_LEFT;
        }
        new.left = offset;
        move_rect(&new, 32, MAX_OFFSET_ENEMY);
        sfRectangleShape_setTextureRect(enemy->obj->rect, new);
        enemy->last_time = get_time_sec(game->clock);
    }
}
