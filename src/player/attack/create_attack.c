/*
** EPITECH PROJECT, 2022
** create_attack.c
** File description:
** create_attack
*/

#include <stdlib.h>
#include <math.h>
#include "rpg.h"

void fill_enemy_arr(attack_t *attack)
{
    int i = 0;

    for (i = 0; i < NB_ENEMIES; i++) {
        attack->enemy_att[i] = -1;
    }
    attack->enemy_att[i] = -2;
}

void create_show_slash(attack_t *slash)
{
    slash->show = malloc(sizeof(sfCircleShape *) * 2);
    slash->show[0] = sfCircleShape_create();
    sfCircleShape_setPosition(slash->show[0],
        (sfVector2f){slash->hitbox[0].x - 35, slash->hitbox[0].y - 35});
    sfCircleShape_setRadius(slash->show[0], 35);
    sfCircleShape_setFillColor(slash->show[0], sfYellow);
    slash->show[1] = NULL;
}

attack_t *create_slash(player_t *player, game_t *game)
{
    attack_t *slash = malloc(sizeof(attack_t));

    slash->hitbox = malloc(sizeof(circle_t) * 2);
    slash->hitbox[0].x =
        player->att_range.x + player->att_range.radius * cosf(0);
    slash->hitbox[0].y =
        player->att_range.y + player->att_range.radius * sinf(0);
    slash->hitbox[0].radius = 35;
    slash->hitbox[1] = (circle_t){-1, -1, -1};
    slash->activate = sfFalse;
    slash->damage = 10;
    slash->enemy_att = malloc(sizeof(int) * (NB_ENEMIES + 1));
    fill_enemy_arr(slash);
    slash->is_active = sfFalse;
    slash->state = inactive;
    create_show_slash(slash);
    slash->update_pos = update_pos_slash;
    slash->sound = create_sound("assets/sounds/attack_normal.wav", game);
    slash->is_played = sfFalse;
    return slash;
}

void create_pierce_hitbox(player_t *player, attack_t *pierce)
{
    float angle = 0.0 / 180.0 * M_PI;
    int x = player->att_range.x + (player->att_range.radius * cosf(angle));
    int y = player->att_range.y + (player->att_range.radius * sinf(angle));
    int i = 0;

    pierce->show = malloc(sizeof(sfCircleShape *) * 6);
    for (i = 0; i < 5; i++) {
        pierce->hitbox[i].x = x + player->last_dir.x * 6 * i;
        pierce->hitbox[i].y = y + player->last_dir.y * 6 * i;
        pierce->hitbox[i].radius = 6;
        pierce->show[i] = sfCircleShape_create();
        sfCircleShape_setPosition(pierce->show[i],
            (sfVector2f){pierce->hitbox[i].x - 6, pierce->hitbox[i].y - 6});
        sfCircleShape_setRadius(pierce->show[i], 6);
        sfCircleShape_setFillColor(pierce->show[i], sfYellow);
    }
    pierce->show[i] = NULL;
    pierce->hitbox[i] = (circle_t){-1, -1, -1};
}

attack_t *create_pierce_attack(player_t *player, game_t *game)
{
    attack_t *pierce = malloc(sizeof(attack_t));

    pierce->hitbox = malloc(sizeof(circle_t) * 6);
    create_pierce_hitbox(player, pierce);
    pierce->damage = 20;
    pierce->activate = sfFalse;
    pierce->damage = 10;
    pierce->enemy_att = malloc(sizeof(int) * (NB_ENEMIES + 1));
    fill_enemy_arr(pierce);
    pierce->is_active = sfFalse;
    pierce->state = inactive;
    pierce->last_time = 0;
    pierce->update_pos = update_pos_pierce;
    pierce->sound = create_sound("assets/sounds/attack_spike.wav", game);
    pierce->is_played = sfFalse;
    return pierce;
}
