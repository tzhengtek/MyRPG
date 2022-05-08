/*
** EPITECH PROJECT, 2022
** attack.c
** File description:
** attack
*/

#include <stdlib.h>
#include <math.h>
#include "rpg.h"

sfBool is_attack_pressed(input_t *inputs)
{
    for (int i = 0; inputs[i].action != null; i++) {
        if (inputs[i].action == attack && inputs[i].pressed == sfTrue)
            return sfTrue;
    }
    return sfFalse;
}

void check_hits(game_t *game, player_t *player)
{
    if (player->attack1->state != inactive &&
        player->attack1->state != finish)
        check_hit(game, player->attack1);
    if (player->attack2->state != inactive &&
        player->attack2->state != finish)
        check_hit(game, player->attack2);
    if (player->attack3->state != inactive &&
        player->attack3->state != finish)
        check_hit(game, player->attack3);
}

void player_attack(game_t *game, player_t *player, sfClock *clock)
{
    sfBool is_attack = is_attack_pressed(game->inputs);

    if (is_attack == sfTrue)
        startup_attack(game, player, clock);
    update_attack(game, player, clock);
    update_hitbox(game, player, clock);
    is_reset_attacks(player, clock);
    check_hits(game, game->player);
    if (player->attack1->state != inactive) {
        player->last_attack = get_time_sec(clock);
        player->last_action = get_time_sec(clock);
    }
}

void create_attacks(player_t *player, game_t *game)
{
    int range = 20;

    player->att_range =
        (circle_t){player->obj->pos.x + player->hitbox.width / 2,
                player->obj->pos.y + (player->hitbox.height / 2) - 3, range};
    player->attack1 = create_slash(player, game);
    player->attack2 = create_slash(player, game);
    player->attack3 = create_pierce_attack(player, game);
}

void free_attack(attack_t *attack)
{
    free(attack->hitbox);
    for (int i = 0; attack->show[i] != NULL; i++)
        sfCircleShape_destroy(attack->show[i]);
    destroy_sound(attack->sound);
    free(attack->show);
    free(attack->enemy_att);
    free(attack);
}
