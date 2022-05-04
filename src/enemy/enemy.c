/*
** EPITECH PROJECT, 2022
** enemy.c
** File description:
** enemy
*/

#include "rpg.h"

void update_enemy_move(game_t *game, enemy_t *enemy, player_t *player)
{
    sfVector2f dist;
    sfVector2f norm;
    sfVector2f vel;

    dist.x = (enemy->pos.x + (enemy->hitbox.width / 2)) -
                (player->obj->pos.x + player->hitbox.width / 2);
    dist.y = (enemy->pos.y + (enemy->hitbox.height / 2)) -
                (player->obj->pos.y + player->hitbox.height / 2);
    norm = normalize_vec(dist);
    vel.x = norm.x * enemy->speed * (get_time_sec(game->clock) - enemy->dtime);
    vel.y = norm.y * enemy->speed * (get_time_sec(game->clock) - enemy->dtime);
    enemy->pos.x += vel.x;
    enemy->pos.y += vel.y;
    // collision()
    enemy->dtime = get_time_sec(game->clock);
    sfRectangleShape_setPosition(enemy->rect, enemy->pos);
}
