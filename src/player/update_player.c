/*
** EPITECH PROJECT, 2022
** update_player.c
** File description:
** update_player
*/

#include <math.h>
#include "rpg.h"

void regenerate_stamina(player_t *player, sfClock *clock, float dtime)
{
    if (get_time_sec(clock) - player->last_action > 0.4) {
        player->stamina += (50.0 / 60.0) * dtime;
    }
    if (player->stamina > player->max_stamina)
        player->stamina = player->max_stamina;
}

sfBool can_move(player_t *player)
{
    if ((player->attack1->state == inactive ||
        player->attack1->state == finish) &&
        (player->attack2->state == inactive ||
        player->attack2->state == finish) &&
        (player->attack3->state == inactive ||
        player->attack3->state == finish))
        return sfTrue;
    return sfFalse;
}

void update_player_hitbox(player_t *player)
{
    player->hitbox.left = player->obj->pos.x + MOVE_HITBOX.x;
    player->hitbox.top = player->obj->pos.y + MOVE_HITBOX.y;
    player->legs.left = player->obj->pos.x + MOVE_HITBOX.x;
    player->legs.top = player->obj->pos.y + MOVE_HITBOX.y + 35;
}

void update_velocity(player_t *player)
{
    if (fabs(player->obj->vel.x) <= 0.005)
        player->obj->vel.x = 0;
    if (fabs(player->obj->vel.y) <= 0.005)
        player->obj->vel.y = 0;
}

void update_player(game_t *game)
{
    float dtime = (get_time_sec(game->clock) - game->player->dtime) * 60;

    if (can_move(game->player) == sfTrue)
        game->player->move(game->player, game->inputs, game, dtime);
    player_attack(game, game->player, game->clock);
    update_velocity(game->player);
    game->player->obj->pos.x += game->player->obj->vel.x * dtime;
    update_player_hitbox(game->player);
    collide_x(game->player, game->collisions);
    game->player->obj->pos.y += game->player->obj->vel.y * dtime;
    update_player_hitbox(game->player);
    collide_y(game->player, game->collisions);
    update_player_anim(game->player, game);
    update_particles(game, game->player->walk_particle);
    regenerate_stamina(game->player, game->clock, dtime);
    update_bar(game->player->stamina_bar,
                game->player->stamina, game->player->max_stamina);
    update_bar(game->player->hp_bar, game->player->hp, P_MAX_HP);
    game->player->dtime = get_time_sec(game->clock);
}
