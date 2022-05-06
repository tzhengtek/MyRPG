/*
** EPITECH PROJECT, 2022
** update_player_anim.c
** File description:
** update_player_anim
*/

#include <math.h>
#include <stdlib.h>
#include "rpg.h"
#include "player_anims.h"

sfBool is_attacking(player_t *player)
{
    if ((player->attack1->state != inactive &&
        player->attack1->state != finish) ||
        (player->attack2->state != inactive &&
        player->attack2->state != finish) ||
        (player->attack3->state != inactive &&
        player->attack3->state != finish))
        return sfTrue;
    return sfFalse;
}

sfBool is_moving(player_t *player)
{
    float x = fabs(player->obj->vel.x);
    float y = fabs(player->obj->vel.y);

    if (x < 0.001)
        x = 0;
    if (y < 0.001)
        y = 0;
    if (x != 0 || y != 0)
        return sfTrue;
    else
        return sfFalse;
}

void get_anim_dir_move(player_t *player)
{
    int offset = player->anims.texture_rect.left;

    if (fabs(player->obj->vel.x) >= fabs(player->obj->vel.y)) {
        if (player->obj->vel.x > 0)
            player->anims.texture_rect = A_RUN_RIGHT;
        else
            player->anims.texture_rect = A_RUN_LEFT;
    } else {
        if (player->obj->vel.y > 0)
            player->anims.texture_rect = A_RUN_DOWN;
        else
            player->anims.texture_rect = A_RUN_UP;
    }
    player->anims.texture_rect.left = offset;
}

void update_move_anim(player_t *player, game_t *game)
{
    if (player->anims.last_anim != MOVE) {
        player->anims.last_anim = MOVE;
        get_anim_dir_move(player);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
        return;
    }
    if (get_time_sec(game->clock) - player->anims.last_time > RUN_UPDATE) {
        get_anim_dir_move(player);
        move_rect(&player->anims.texture_rect,
                SPRITE_W, MAX_OFFSET_RUN + A_RUN_RIGHT.left);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
        player->walk_particle = particle_list_append
                (player->walk_particle, create_walk_particle(game, player));
    }
}

void get_anim_dir_idle(player_t *player)
{
    if (player->last_dir.x != 0) {
        if (player->last_dir.x > 0)
            player->anims.texture_rect = A_IDLE_RIGHT;
        else
            player->anims.texture_rect = A_IDLE_LEFT;
    }
    if (player->last_dir.y != 0 && player->last_dir.x == 0) {
        if (player->last_dir.y > 0)
            player->anims.texture_rect = A_IDLE_DOWN;
        else
            player->anims.texture_rect = A_IDLE_UP;
    }
}

void update_idle_anim(player_t *player, game_t *game)
{
    int offset = 0;

    if (player->anims.last_anim != IDLE) {
        player->anims.last_anim = IDLE;
        get_anim_dir_idle(player);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
        return;
    }
    if (get_time_sec(game->clock) - player->anims.last_time > IDLE_UPDATE) {
        offset = player->anims.texture_rect.left;
        get_anim_dir_idle(player);
        player->anims.texture_rect.left = offset;
        move_rect(&player->anims.texture_rect,
                SPRITE_W, MAX_OFFSET_IDLE + A_IDLE_RIGHT.left);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
    }
}

void update_player_anim(player_t *player, game_t *game)
{
    if (is_attacking(player) == sfTrue) {
        update_player_attack_anim(player, game);
        return;
    }
    // if (player->dodge.is_dodge == sfTrue) {
    //     update_dodge_anim(player, game);
    //     return;
    // }
    if (is_moving(player) == sfTrue) {
        update_move_anim(player, game);
        return;
    } else {
        update_idle_anim(player, game);
        return;
    }
}
