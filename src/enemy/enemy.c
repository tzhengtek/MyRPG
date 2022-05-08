/*
** EPITECH PROJECT, 2022
** enemy.c
** File description:
** enemy
*/

#include <stdlib.h>
#include "rpg.h"
#include "enemy_anim.h"

void update_enemy_move(game_t *game, enemy_t *enemy, sfVector2f point)
{
    sfVector2f dist;
    sfVector2f norm;

    dist.x = (enemy->obj->pos.x + (enemy->hitbox.width / 2)) - point.x;
    dist.y = (enemy->obj->pos.y + (enemy->hitbox.height / 2)) - point.y;
    norm = normalize_vec(dist);
    enemy->obj->vel.x = -1 * norm.x * enemy->speed *
                        (get_time_sec(game->clock) - enemy->dtime);
    enemy->obj->vel.y = -1 * norm.y * enemy->speed *
                        (get_time_sec(game->clock) - enemy->dtime);
    enemy->obj->pos.x += enemy->obj->vel.x;
    enemy_collide_x(enemy, game->collisions);
    enemy->obj->pos.y += enemy->obj->vel.y;
    enemy_collide_y(enemy, game->collisions);
    enemy->dtime = get_time_sec(game->clock);
    sfRectangleShape_setPosition(enemy->obj->rect, enemy->obj->pos);
    enemy->activate.x = enemy->obj->pos.x + (enemy->hitbox.width / 2);
    enemy->activate.y = enemy->obj->pos.y + (enemy->hitbox.height / 2);
}

void update_enemy_knockback(game_t *game, enemy_t *enemy)
{
    enemy->obj->vel = enemy->knockback.dir;
    if (get_time_sec(game->clock) -
        enemy->knockback.last_time > enemy->knockback.duration) {
        enemy->knockback.is_kb = false;
        return;
    }
    enemy->obj->vel.x *=
        enemy->knockback.speed * (get_time_sec(game->clock) - enemy->dtime);
    enemy->obj->vel.y *=
        enemy->knockback.speed * (get_time_sec(game->clock) - enemy->dtime);
    enemy->obj->pos.x += enemy->obj->vel.x;
    enemy_collide_x(enemy, game->collisions);
    enemy->obj->pos.y += enemy->obj->vel.y;
    enemy_collide_y(enemy, game->collisions);
    enemy->dtime = get_time_sec(game->clock);
    sfRectangleShape_setPosition(enemy->obj->rect, enemy->obj->pos);
    enemy->activate.x = enemy->obj->pos.x + (enemy->hitbox.width / 2);
    enemy->activate.y = enemy->obj->pos.y + (enemy->hitbox.height / 2);
}

void update_enemy(game_t *game, enemy_t *enemy)
{
    sfVector2f plr_pos =
            {game->player->hitbox.left + game->player->hitbox.width / 2,
            game->player->hitbox.top + game->player->hitbox.height / 2};

    if (enemy->knockback.is_kb == true) {
        update_enemy_knockback(game, enemy);
        enemy->hitbox.left = enemy->obj->pos.x;
        enemy->hitbox.top = enemy->obj->pos.y;
        return;
    }
    if (is_coll_point_circ(plr_pos, enemy->activate)) {
        update_enemy_move(game, enemy, plr_pos);
        enemy->hitbox.left = enemy->obj->pos.x;
        enemy->hitbox.top = enemy->obj->pos.y;
    } else
        enemy->dtime = get_time_sec(game->clock);
    update_enemy_anim(game, enemy);
}

enemy_t *create_enemy(game_t *game, sfVector2f pos)
{
    enemy_t *enemy = malloc(sizeof(enemy_t));

    enemy->obj = create_gameobject();
    enemy->obj->pos = pos;
    enemy->hp = 20;
    enemy->knockback = (knockback_t){false, (sfVector2f){0, 0}, 0, 0, 0};
    enemy->hitbox = (sfIntRect){pos.x, pos.y, E_SIZE.x, E_SIZE.y};
    enemy->activate = (circle_t){pos.x + enemy->hitbox.width / 2,
                                pos.y + enemy->hitbox.height / 2, 800};
    enemy->dtime = 0;
    enemy->speed = 100;
    enemy->last_time = 0;
    enemy->update = update_enemy;
    sfRectangleShape_setPosition(enemy->obj->rect, pos);
    sfRectangleShape_setSize(enemy->obj->rect, E_SIZE);
    sfRectangleShape_setTexture(enemy->obj->rect, game->spritesheet, 0);
    sfRectangleShape_setTextureRect(enemy->obj->rect, ENEMY_RIGHT);
    return enemy;
}

void free_enemy(enemy_t *enemy)
{
    free_gameobject(enemy->obj);
    free(enemy);
}
