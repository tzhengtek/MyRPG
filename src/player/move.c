/*
** EPITECH PROJECT, 2022
** move.c
** File description:
** move
*/

#include "rpg.h"
#include <math.h>

void apply_move(player_t *player, sfVector2f dir, float speed, float dtime)
{
    if (dir.x != 0 && dir.y != 0) {
        player->obj->vel.x +=
            (sqrtf(powf(speed, 2) * 2) / 2 * dir.x) * dtime;
        player->obj->vel.y +=
            (sqrtf(powf(speed, 2) * 2) / 2 * dir.y) * dtime;
    } else {
        player->obj->vel.x += (speed * dir.x) * dtime;
        player->obj->vel.y += (speed * dir.y) * dtime;
    }
}

void get_inputs_move
(player_t *player, input_t *inputs, sfClock *clock, sfVector2f *dir)
{
    for (int i = 0; inputs[i].action != null; i++) {
        if (inputs[i].action == up && inputs[i].pressed == sfTrue)
            dir->y -= 1;
        if (inputs[i].action == right && inputs[i].pressed == sfTrue)
            dir->x += 1;
        if (inputs[i].action == down && inputs[i].pressed == sfTrue)
            dir->y += 1;
        if (inputs[i].action == left && inputs[i].pressed == sfTrue)
            dir->x -= 1;
        if (inputs[i].action == dodge && inputs[i].pressed == sfTrue &&
            get_time_sec(clock) - player->last_dodge > 0.6)
            player->dodge.is_dodge = sfTrue;
    }
}

void apply_y_friction(player_t *player, float friction)
{
    if (player->obj->vel.y > 0) {
        if (0 <= player->obj->vel.y - (player->obj->vel.y * friction))
            player->obj->vel.y -= player->obj->vel.y * friction;
        else
            player->obj->vel.y = 0;
    } else if (player->obj->vel.y < 0) {
        if (0 >= player->obj->vel.y - (player->obj->vel.y * friction))
            player->obj->vel.y -= player->obj->vel.y * friction;
        else
            player->obj->vel.y = 0;
    }
}

void apply_friction(player_t *player, float friction)
{
    if (player->obj->vel.x > 0) {
        if (0 <= player->obj->vel.x - (player->obj->vel.x * friction))
            player->obj->vel.x -= player->obj->vel.x * friction;
        else
            player->obj->vel.x = 0;
    } else if (player->obj->vel.x < 0) {
        if (0 >= player->obj->vel.x - (player->obj->vel.x * friction))
            player->obj->vel.x -= player->obj->vel.x * friction;
        else
            player->obj->vel.x = 0;
    }
    apply_y_friction(player, friction);
}

void move_player(player_t *player, input_t *inputs, game_t *game, float dtime)
{
    float friction = 0.55 * dtime;
    sfVector2f dir = {0, 0};

    apply_friction(player, friction);
    if (player->dodge.is_dodge == sfTrue) {
        do_dodge(player, inputs, game->clock, dtime);
        if (player->dodge.is_dodge == sfTrue)
            return;
        else
            player->obj->vel = (sfVector2f){0, 0};
    }
    get_inputs_move(player, inputs, game->clock, &dir);
    apply_move(player, dir, player->speed, dtime);
    if (!(dir.x == 0 && dir.y == 0))
        player->last_dir = dir;
    if (player->dodge.is_dodge == sfTrue)
        setup_dodge(player, inputs, game->clock, dtime);
}
