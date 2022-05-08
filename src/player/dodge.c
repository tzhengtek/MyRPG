/*
** EPITECH PROJECT, 2022
** dodge.c
** File description:
** dodge
*/

#include "rpg.h"
#include <math.h>

void get_inputs_dodge(player_t *player, input_t *inputs, sfVector2f *dir)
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
    }
}

void do_dodge(player_t *player, input_t *inputs, sfClock *clock, float dtime)
{
    sfVector2f dir = {0, 0};

    if (get_time_sec(clock) - player->dodge.update > player->invincible_dur &&
        get_time_sec(clock) - player->time_hit > 1)
        player->invincible = sfFalse;
    if (get_time_sec(clock) - player->dodge.update > player->dodge.cd) {
        player->dodge.is_dodge = sfFalse;
        return;
    }
    player->last_action = get_time_sec(clock);
    player->dodge.base_vel.x -= player->dodge.base_vel.x * (0.15 * dtime);
    player->dodge.base_vel.y -= player->dodge.base_vel.y * (0.15 * dtime);
    player->obj->vel = player->dodge.base_vel;
    get_inputs_dodge(player, inputs, &dir);
    apply_move(player, dir, 5, 1);
}

void setup_dodge_speed(player_t * player, sfVector2f dir, float dtime)
{
    if (dir.x != 0 && dir.y != 0) {
        player->dodge.base_vel.x +=
            (sqrtf(powf(player->dodge_speed, 2) * 2) / 2 * dir.x);
        player->dodge.base_vel.y +=
            (sqrtf(powf(player->dodge_speed, 2) * 2) / 2 * dir.y);
    } else {
        player->dodge.base_vel.x += (player->dodge_speed * dir.x);
        player->dodge.base_vel.y += (player->dodge_speed * dir.y);
    }
}

void setup_dodge
(player_t *player, input_t *inputs, sfClock *clock, float dtime)
{
    sfVector2f dir = {0, 0};

    if (player->stamina < player->dodge.cost) {
        player->dodge.is_dodge = sfFalse;
        return;
    }
    player->stamina -= player->dodge.cost;
    player->last_action = get_time_sec(clock);
    player->dodge.base_vel = (sfVector2f){0, 0};
    player->dodge.update = get_time_sec(clock);
    player->last_dodge = get_time_sec(clock);
    get_inputs_dodge(player, inputs, &dir);
    if (dir.x == 0 && dir.y == 0)
        setup_dodge_speed(player, player->last_dir, dtime);
    else
        setup_dodge_speed(player, dir, dtime);
    player->invincible = sfTrue;
    player->obj->vel.x = player->dodge.base_vel.x;
    player->obj->vel.y = player->dodge.base_vel.y;
}
