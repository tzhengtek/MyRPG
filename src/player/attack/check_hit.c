/*
** EPITECH PROJECT, 2022
** check_hit.c
** File description:
** check_hit
*/

#include <stdlib.h>
#include <math.h>
#include "rpg.h"

bool already_hit(int *hitted, int id)
{
    for (int i = 0; hitted[i] != -2 && hitted[i] != -1; i++) {
        if (hitted[i] == id)
            return true;
    }
    return false;
}

void setup_hit_enemy
(game_t *game, player_t *player, enemy_t *enemy, attack_t *atk)
{
    enemy->knockback.dir = (sfVector2f){0, 0};
    if (player->last_dir.x > 0)
        enemy->knockback.dir.x = 1;
    if (player->last_dir.x < 0)
        enemy->knockback.dir.x = -1;
    if (player->last_dir.y > 0 && player->last_dir.x == 0)
        enemy->knockback.dir.y = 1;
    if (player->last_dir.y < 0 && player->last_dir.x == 0)
        enemy->knockback.dir.y = -1;
    enemy->knockback.duration = 0.15;
    enemy->knockback.is_kb = true;
    enemy->knockback.speed = 300;
    enemy->knockback.last_time = get_time_sec(game->clock);
    enemy->hp -= atk->damage;
    if (enemy->hp <= 0) {
        player->levl.xp += 10;
        game->dialogue->kill++;
    }
}

void append_enemy(int *list, int id)
{
    for (int i = 0; list[i] != -2; i++) {
        if (list[i] == -1) {
            list[i] = id;
            return;
        }
    }
}

void cond_check_hit(game_t *game, attack_t *atk, int i, int j)
{
    if (already_hit(atk->enemy_att, j) == false &&
        atk->state == active_hitbox &&
        is_coll_rect_circ
            (game->enemies[j]->hitbox, atk->hitbox[i]) == sfTrue &&
        game->enemies[j]->hp > 0) {
        setup_hit_enemy(game, game->player, game->enemies[j], atk);
        append_enemy(atk->enemy_att, j);
    }
}

void check_hit(game_t *game, attack_t *atk)
{
    for (int i = 0; atk->hitbox[i].x != -1; i++) {
        for (int j = 0; game->enemies[j] != NULL; j++) {
            cond_check_hit(game, atk, i, j);
        }
    }
}
