/*
** EPITECH PROJECT, 2022
** update_player_attack_anim.c
** File description:
** update_player_attack_anim
*/

#include "rpg.h"
#include "player_anims.h"

int current_attack_nb(player_t *player)
{
    if (player->attack1->state != inactive && player->attack1->state != finish)
        return 1;
    if (player->attack1->state == finish &&
        player->attack2->state != inactive && player->attack2->state != finish)
        return 2;
    if (player->attack2->state == finish &&
        player->attack3->state != inactive && player->attack3->state != finish)
        return 3;
    return -1;
}

void update_player_attack_anim(player_t *player, game_t *game)
{
    int nb_attack = current_attack_nb(player);

    if (nb_attack == 1)
        update_player_attack1_anim(player, game);
    if (nb_attack == 2)
        update_player_attack2_anim(player, game);
    if (nb_attack == 3)
        update_player_attack3_anim(player, game);
}
