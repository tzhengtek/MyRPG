/*
** EPITECH PROJECT, 2022
** collide.c
** File description:
** enemy_collide
*/

#include "map.h"
#include "macro_layer.h"
#include "rpg.h"

static void enemy_cond_collide_x
(enemy_t *enemy, bool **collisions, sfVector2f enemy_pos, sfVector2i coord)
{
    sfVector2f block_pos = {0, 0};
    sfIntRect block_hitbox = {0, 0, SIZE, SIZE};

    block_pos = (sfVector2f){coord.x * SIZE, coord.y * SIZE};
    if (collisions[coord.y][coord.x] == true &&
        collide_rects
        (enemy_pos, enemy->hitbox, block_pos, block_hitbox) == sfTrue) {
        if (enemy->obj->vel.x > 0)
            enemy->obj->pos.x = block_pos.x - E_SIZE.x;
        else if (enemy->obj->vel.x < 0)
            enemy->obj->pos.x = block_pos.x + SIZE;
        enemy->obj->vel.x = 0;
    }
}

void enemy_collide_x(enemy_t *enemy, bool **collisions)
{
    sfVector2f enemy_pos = enemy->obj->pos;
    sfVector2i coord = {0, 0};

    for (coord.y = 0; coord.y < SIZE_MAP_Y + LIMIT_Y; coord.y++) {
        for (coord.x = 0; coord.x < SIZE_MAP_X + LIMIT_X; coord.x++) {
            enemy_cond_collide_x(enemy, collisions, enemy_pos, coord);
        }
    }
    enemy->hitbox.left = enemy->obj->pos.x;
    enemy->hitbox.top = enemy->obj->pos.y;
}

static void enemy_cond_collide_y
(enemy_t *enemy, bool **collisions, sfVector2f enemy_pos, sfVector2i coord)
{
    sfVector2f block_pos = {0, 0};
    sfIntRect block_hitbox = {0, 0, SIZE, SIZE};

    block_pos = (sfVector2f){coord.x * SIZE, coord.y * SIZE};
    if (collisions[coord.y][coord.x] == true &&
        collide_rects
        (enemy_pos, enemy->hitbox, block_pos, block_hitbox) == sfTrue) {
        if (enemy->obj->vel.y > 0)
            enemy->obj->pos.y = block_pos.y - E_SIZE.y;
        else if (enemy->obj->vel.y < 0)
            enemy->obj->pos.y = block_pos.y + SIZE;
        enemy->obj->vel.y = 0;
    }
}

void enemy_collide_y(enemy_t *enemy, bool **collisions)
{
    sfVector2f enemy_pos = enemy->obj->pos;
    sfVector2i coord = {0, 0};

    for (coord.y = 0; coord.y < SIZE_MAP_Y + LIMIT_Y; coord.y++) {
        for (coord.x = 0; coord.x < SIZE_MAP_X + LIMIT_X; coord.x++) {
            enemy_cond_collide_y(enemy, collisions, enemy_pos, coord);
        }
    }
    enemy->hitbox.left = enemy->obj->pos.x;
    enemy->hitbox.top = enemy->obj->pos.y;
}
