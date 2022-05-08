/*
** EPITECH PROJECT, 2022
** player_collision.c
** File description:
** player_collision
*/

#include <stdbool.h>
#include "map.h"
#include "player_anims.h"
#include "macro_layer.h"
#include "rpg.h"

static void cond_collide_x
(player_t *player, bool **collisions, sfVector2f plr_pos, sfVector2i coord)
{
    sfVector2f block_pos = {0, 0};
    sfIntRect block_hitbox = {0, 0, SIZE, SIZE};

    block_pos = (sfVector2f){coord.x * SIZE, coord.y * SIZE};
    if (collisions[coord.y][coord.x] == true &&
        collide_rects
        (plr_pos, player->legs, block_pos, block_hitbox) == sfTrue) {
        if (player->obj->vel.x > 0)
            player->obj->pos.x = block_pos.x - P_SIZE + MOVE_HITBOX.x;
        else if (player->obj->vel.x < 0)
            player->obj->pos.x = block_pos.x + SIZE - MOVE_HITBOX.x;
        player->obj->vel.x = 0;
    }
}

void collide_x(player_t *player, bool **collisions)
{
    sfVector2f plr_pos = {player->legs.left, player->legs.top};
    sfVector2i coord = {0, 0};

    for (coord.y = 0; coord.y < SIZE_MAP_Y + (LIMIT_Y * 2); coord.y++) {
        for (coord.x = 0; coord.x < SIZE_MAP_X + (LIMIT_X * 2); coord.x++) {
            cond_collide_x(player, collisions, plr_pos, coord);
        }
    }
    update_player_hitbox(player);
}

static void cond_collide_y
(player_t *player, bool **collisions, sfVector2f plr_pos, sfVector2i coord)
{
    sfVector2f block_pos = {0, 0};
    sfIntRect block_hitbox = {0, 0, SIZE, SIZE};

    block_pos = (sfVector2f){coord.x * SIZE, coord.y * SIZE};
    if (collisions[coord.y][coord.x] == true &&
        collide_rects
        (plr_pos, player->legs, block_pos, block_hitbox) == sfTrue) {
        if (player->obj->vel.y > 0)
            player->obj->pos.y = block_pos.y - P_SIZE + player->legs.height;
        else if (player->obj->vel.y < 0)
            player->obj->pos.y = block_pos.y + SIZE - MOVE_HITBOX.y - 35;
        player->obj->vel.y = 0;
    }
}

void collide_y(player_t *player, bool **collisions)
{
    sfVector2f plr_pos = {player->legs.left, player->legs.top};
    sfVector2i coord = {0, 0};

    for (coord.y = 0; coord.y < SIZE_MAP_Y + (LIMIT_Y * 2); coord.y++) {
        for (coord.x = 0; coord.x < SIZE_MAP_X + (LIMIT_X * 2); coord.x++) {
            cond_collide_y(player, collisions, plr_pos, coord);
        }
    }
    update_player_hitbox(player);
}
