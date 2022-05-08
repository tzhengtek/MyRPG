/*
** EPITECH PROJECT, 2022
** update_player_attack1_anim.c
** File description:
** update_player_attack1_anim
*/

#include "rpg.h"
#include "player_anims.h"

void update_player_attack1_anim_startup(player_t *player, game_t *game)
{
    float update = SLASH_STARTUP / 5;

    if (get_time_sec(game->clock) - player->anims.last_time > update) {
        move_rect(&player->anims.texture_rect,
                SPRITE_W, MAX_OFFSET_SLASH + A_ATTACK_SLASH_RIGHT.left);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
    }
}

void update_player_attack1_anim_active(player_t *player, game_t *game)
{
    float update = SLASH_ACTIVE / 2;

    if (get_time_sec(game->clock) - player->anims.last_time > update) {
        move_rect(&player->anims.texture_rect,
                SPRITE_W, MAX_OFFSET_SLASH + A_ATTACK_SLASH_RIGHT.left);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
    }
    if (player->attack1->is_played == sfFalse) {
        sfSound_stop(player->attack1->sound->sound);
        sfSound_play(player->attack1->sound->sound);
        player->attack1->is_played = sfTrue;
    }
}

void update_player_attack1_anim_recovery(player_t *player, game_t *game)
{
    float update = SLASH_RECOVERY / 3;

    if (get_time_sec(game->clock) - player->anims.last_time > update) {
        move_rect(&player->anims.texture_rect,
                SPRITE_W, MAX_OFFSET_SLASH + A_ATTACK_SLASH_RIGHT.left);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
    }
}

void get_anim_dir_attack1(player_t *player)
{
    if (player->last_dir.x != 0) {
        if (player->last_dir.x > 0)
            player->anims.texture_rect = A_ATTACK_SLASH_RIGHT;
        else
            player->anims.texture_rect = A_ATTACK_SLASH_LEFT;
    }
    if (player->last_dir.y != 0 && player->last_dir.x == 0) {
        if (player->last_dir.y > 0)
            player->anims.texture_rect = A_ATTACK_SLASH_DOWN;
        else
            player->anims.texture_rect = A_ATTACK_SLASH_UP;
    }
}

void update_player_attack1_anim(player_t *player, game_t *game)
{
    if (player->anims.last_anim != ATTACK1) {
        player->anims.last_anim = ATTACK1;
        get_anim_dir_attack1(player);
        sfRectangleShape_setTextureRect
            (player->obj->rect, player->anims.texture_rect);
        player->anims.last_time = get_time_sec(game->clock);
        return;
    }
    if (player->attack1->state == startup)
        update_player_attack1_anim_startup(player, game);
    if (player->attack1->state == active_hitbox)
        update_player_attack1_anim_active(player, game);
    if (player->attack1->state == recovery)
        update_player_attack1_anim_recovery(player, game);
}

