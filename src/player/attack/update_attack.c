/*
** EPITECH PROJECT, 2022
** update_attack.c
** File description:
** update_attack
*/

#include "rpg.h"
#include "player_anims.h"

void update_first_attack(game_t *game, player_t *player, sfClock *clock)
{
    player->obj->vel = (sfVector2f){0, 0};
    if (player->attack1->state == startup &&
        get_time_sec(clock) - player->attack1->last_time > SLASH_STARTUP) {
        player->attack1->state = active_hitbox;
        player->attack1->last_time = get_time_sec(clock);
    }
    if (player->attack1->state == active_hitbox &&
        get_time_sec(clock) - player->attack1->last_time > SLASH_ACTIVE) {
        player->attack1->state = recovery;
        player->attack1->last_time = get_time_sec(clock);
    }
    if (player->attack1->state == recovery &&
        get_time_sec(clock) - player->attack1->last_time > SLASH_RECOVERY) {
        player->attack1->state = finish;
        player->attack1->last_time = get_time_sec(clock);
    }
}

void update_second_attack(game_t *game, player_t *player, sfClock *clock)
{
    player->obj->vel = (sfVector2f){0, 0};
    if (player->attack2->state == startup &&
        get_time_sec(clock) - player->attack2->last_time > SLASH_STARTUP) {
        player->attack2->state = active_hitbox;
        player->attack2->last_time = get_time_sec(clock);
    }
    if (player->attack2->state == active_hitbox &&
        get_time_sec(clock) - player->attack2->last_time > SLASH_ACTIVE) {
        player->attack2->state = recovery;
        player->attack2->last_time = get_time_sec(clock);
    }
    if (player->attack2->state == recovery &&
        get_time_sec(clock) - player->attack2->last_time > SLASH_RECOVERY) {
        player->attack2->state = finish;
        player->attack2->last_time = get_time_sec(clock);
    }
}

void update_third_attack(game_t *game, player_t *player, sfClock *clock)
{
    player->obj->vel = (sfVector2f){0, 0};
    if (player->attack3->state == startup &&
        get_time_sec(clock) - player->attack3->last_time > SPIKE_STARTUP) {
        player->attack3->state = active_hitbox;
        player->attack3->last_time = get_time_sec(clock);
    }
    if (player->attack3->state == active_hitbox &&
        get_time_sec(clock) - player->attack3->last_time < 0.05) {
        apply_move(player, player->last_dir, 7, 1);
    }
    if (player->attack3->state == active_hitbox &&
        get_time_sec(clock) - player->attack3->last_time > SPIKE_ACTIVE) {
        player->attack3->state = recovery;
        player->attack3->last_time = get_time_sec(clock);
    }
    if (player->attack3->state == recovery &&
        get_time_sec(clock) - player->attack3->last_time > SPIKE_RECOVERY) {
        player->attack3->state = finish;
        player->attack3->last_time = get_time_sec(clock);
    }
}

void update_attack(game_t *game, player_t *player, sfClock *clock)
{
    if (player->attack1->state != inactive && player->attack1->state != finish)
        update_first_attack(game, player, clock);
    if (player->attack2->state != inactive && player->attack2->state != finish)
        update_second_attack(game, player, clock);
    if (player->attack3->state != inactive && player->attack3->state != finish)
        update_third_attack(game, player, clock);
}
