/*
** EPITECH PROJECT, 2022
** inventory_intput.c
** File description:
** inventory_intput
*/

#include "rpg.h"
#include <stdlib.h>

void use_item_up(game_t *game)
{
    if (game->item_equip_g[0]->item_use->item->type == none)
        return;
    if (game->item_equip_g[0]->item_use->item->type == hp_pot) {
        game->item_equip_g[0]->item_use->item->type = none;
        game->player->hp += 10;
    }
    if (game->item_equip_g[0]->item_use->item->type == dmg_pot) {
        game->item_equip_g[0]->item_use->item->type = none;
        game->player->attack1->damage += 2;
        game->player->attack2->damage += 2;
        game->player->attack3->damage += 2;
    };
    game->inv.itemequip[0]->item->type = none;
    (game->inv.iteminv[game->item_equip_g[0]->item_use->item_id]->item->type
    = none);
}

void use_item_left(game_t *game)
{
    if (game->item_equip_g[1]->item_use->item->type == none)
        return;
    if (game->item_equip_g[1]->item_use->item->type == hp_pot) {
        game->item_equip_g[1]->item_use->item->type = none;
        game->player->hp += 10;
    }
    if (game->item_equip_g[1]->item_use->item->type == dmg_pot) {
        game->item_equip_g[1]->item_use->item->type = none;
        game->player->attack1->damage += 2;
        game->player->attack2->damage += 2;
        game->player->attack3->damage += 2;
    }
    game->inv.itemequip[1]->item->type = none;
    (game->inv.iteminv[game->item_equip_g[1]->item_use->item_id]->item->type
    = none);
}

void use_item_rigth(game_t *game)
{
    if (game->item_equip_g[2]->item_use->item->type == none)
        return;
    if (game->item_equip_g[2]->item_use->item->type == hp_pot) {
        game->item_equip_g[2]->item_use->item->type = none;
        game->player->hp += 10;
    }
    if (game->item_equip_g[2]->item_use->item->type == dmg_pot) {
        game->item_equip_g[2]->item_use->item->type = none;
        game->player->attack1->damage += 2;
        game->player->attack2->damage += 2;
        game->player->attack3->damage += 2;
    }
    game->inv.itemequip[2]->item->type = none;
    (game->inv.iteminv[game->item_equip_g[2]->item_use->item_id]->item->type
    = none);
}

void use_item_down(game_t *game)
{
    if (game->item_equip_g[3]->item_use->item->type == none)
        return;
    if (game->item_equip_g[3]->item_use->item->type == hp_pot) {
        game->item_equip_g[3]->item_use->item->type = none;
        game->player->hp += 10;
    }
    if (game->item_equip_g[3]->item_use->item->type == dmg_pot) {
        game->item_equip_g[3]->item_use->item->type = none;
        game->player->attack1->damage += 2;
        game->player->attack2->damage += 2;
        game->player->attack3->damage += 2;
    }
    game->inv.itemequip[3]->item->type = none;
    (game->inv.iteminv[game->item_equip_g[3]->item_use->item_id]->item->type
    = none);
}

void use_item(game_t *game)
{
    for (int j = 0; game->inputs[j].action != null; j++) {
        if (game->inputs[j].action == keyitem1
        && game->inputs[j].pressed == sfTrue) {
            use_item_up(game);
        }
        if (game->inputs[j].action == keyitem2
        && game->inputs[j].pressed == sfTrue) {
            use_item_left(game);
        }
        if (game->inputs[j].action == keyitem3
        && game->inputs[j].pressed == sfTrue) {
            use_item_rigth(game);
        }
        if (game->inputs[j].action == keyitem4
        && game->inputs[j].pressed == sfTrue) {
            use_item_down(game);
        }
    }
}
