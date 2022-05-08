/*
** EPITECH PROJECT, 2022
** free_inv.c
** File description:
** free_inv
*/

#include "rpg.h"
#include <stdlib.h>


static void free_inv_equip(game_t *game)
{
    for (int i = 0; game->item_equip_g[i] != NULL; i++) {
        sfRectangleShape_destroy(game->item_equip_g[i]->item_use->item
        ->rectshape);
        free(game->item_equip_g[i]->item_use->item);
        free(game->item_equip_g[i]->item_use);
        sfRectangleShape_destroy(game->item_equip_g[i]->item_place->rect);
        free(game->item_equip_g[i]->item_place);
        free(game->item_equip_g[i]);
    }
    free(game->item_equip_g);
}

static void free_inv_item(game_t *game)
{
    for (int i = 0; game->inv.itemequip[i] != NULL; i++) {
        sfTexture_destroy(game->inv.itemequip[i]->item->spritesheet);
        sfRectangleShape_destroy(game->inv.itemequip[i]->item->rectshape);
        free(game->inv.itemequip[i]->item);
        free(game->inv.itemequip[i]);
    }
    free(game->inv.itemequip);
}

static void free_inv_menu(game_t *game)
{
    for (int i = 0; game->inv.iteminv[i] != NULL; i++) {
        sfTexture_destroy(game->inv.iteminv[i]->item->spritesheet);
        sfRectangleShape_destroy(game->inv.iteminv[i]->item->rectshape);
        free(game->inv.iteminv[i]->item);
        free(game->inv.iteminv[i]);
    }
    free(game->inv.iteminv);
    for (int i = 0; game->inv.equip[i] != NULL; i++) {
        sfRectangleShape_destroy(game->inv.equip[i]->rect);
        free(game->inv.equip[i]);
    }
    free(game->inv.equip);
}

void free_inventory(game_t *game)
{
    free_inv_equip(game);
    free_inv_item(game);
    free_inv_menu(game);
    for (int i = 0; game->inv.place[i] != NULL; i++) {
        sfRectangleShape_destroy(game->inv.place[i]->rect);
        free(game->inv.place[i]);
    }
    free(game->inv.place);
}
