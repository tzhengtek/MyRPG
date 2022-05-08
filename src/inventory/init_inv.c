/*
** EPITECH PROJECT, 2022
** init_inv.c
** File description:
** init_inv
*/

#include "rpg.h"
#include <stdio.h>
#include <stdlib.h>

static void init_place_values(invplace_t *place)
{
    sfRectangleShape_setFillColor(place->rect, sfBlue);
    sfRectangleShape_setPosition(place->rect, place->pos);
    sfRectangleShape_setSize(place->rect, (sfVector2f){75, 75});
    sfRectangleShape_setOrigin(place->rect, (sfVector2f){75/2,75/2});
}

item_t *creat_item(itemid_t x, sfIntRect rect_sprit, sfVector2f pos,
sfTexture *spritesheet)
{
    item_t *item = malloc(sizeof(item_t));

    item->type = x;
    item->pos = pos;
    item->rect_sprit = rect_sprit;
    item->rectshape = sfRectangleShape_create();
    item->is_on = sfFalse;
    item->spritesheet = spritesheet;
    sfRectangleShape_setTexture(item->rectshape, item->spritesheet, 0);
    sfRectangleShape_setOrigin(item->rectshape, (sfVector2f){50/2,75/2});
    sfRectangleShape_setPosition(item->rectshape, item->pos);
    sfRectangleShape_setSize(item->rectshape, (sfVector2f){16*4, 16*4});
    sfRectangleShape_setTextureRect(item->rectshape, item->rect_sprit);
    return item;
}

static void init_game_place_values(game_t *game, int i)
{
    game->item_equip_g[i]->item_place->rect = sfRectangleShape_create();
    sfRectangleShape_setFillColor(game->item_equip_g[i]->item_place->rect,
    sfBlack);
    sfRectangleShape_setSize(game->item_equip_g[i]->item_place->rect,
    (sfVector2f){50, 75});
    sfRectangleShape_setOrigin(game->item_equip_g[i]->item_place->rect,
    (sfVector2f){50/2,75/2});
}

void init_pos_values(game_t *game)
{
    game->item_equip_g[0]->item_use->item->pos = (sfVector2f){1150, 450};
    game->item_equip_g[1]->item_use->item->pos = (sfVector2f){1120, 540};
    game->item_equip_g[2]->item_use->item->pos = (sfVector2f){1180, 540};
    game->item_equip_g[3]->item_use->item->pos = (sfVector2f){1150, 630};
    game->item_equip_g[0]->item_place->pos = (sfVector2f){1150, 450};
    game->item_equip_g[1]->item_place->pos = (sfVector2f){1120, 540};
    game->item_equip_g[2]->item_place->pos = (sfVector2f){1180, 540};
    game->item_equip_g[3]->item_place->pos = (sfVector2f){1150, 630};
    game->item_equip_g[4] = NULL;
}

void init_item_use(game_t *game)
{
    game->item_equip_g = malloc(sizeof(item_inuse_t*) * 5);
    for (int i = 0; i != 4; i++) {
        game->item_equip_g[i] = malloc(sizeof(item_inuse_t));
        game->item_equip_g[i]->item_use = malloc(sizeof(equip_item_t));
        game->item_equip_g[i]->item_use->item = malloc(sizeof(item_t));
        (game->item_equip_g[i]->item_use->item->rectshape
        = sfRectangleShape_create());
        (sfRectangleShape_setSize(game->item_equip_g[i]->item_use
        ->item->rectshape, (sfVector2f){50, 75}));
        (sfRectangleShape_setOrigin(game->item_equip_g[i]->item_use
        ->item->rectshape, (sfVector2f){50/2,75/2}));
        game->item_equip_g[i]->item_place = malloc(sizeof(invplace_t));
        init_game_place_values(game, i);
    }
    init_pos_values(game);
}
void init_item_enum(inv_item_t **iteminv)
{
    iteminv[0]->item->type = hp_pot;
    iteminv[1]->item->type = hp_pot;
    iteminv[2]->item->type = hp_pot;
    iteminv[3]->item->type = hp_pot;
    iteminv[4]->item->type = dmg_pot;
    iteminv[5]->item->type = dmg_pot;
    iteminv[6]->item->type = dmg_pot;
    iteminv[7]->item->type = dmg_pot;
    iteminv[8] = NULL;
}

static void init_iteminv_inv(inv_item_t **iteminv)
{
    sfVector2f pos = {100, 275};

    for (int i = 0; i != 8; i++) {
        iteminv[i] = malloc(sizeof(inv_item_t));
        iteminv[i]->item = creat_item(none, (sfIntRect){16, 960, 16, 16},
        pos, sfTexture_createFromFile("assets/textures/spritesheet.png", NULL));
        iteminv[i]->max = 1;
        iteminv[i]->nbr = 1;
        iteminv[i]->is_equip = sfFalse;
        iteminv[i]->can_equip = sfFalse;
        iteminv[i]->deplace_in_inv = follow_mouse;
        if (pos.x >= 340) {
            pos.y = 375;
            pos.x = 100;
        } else
            pos.x += 90;
        sfRectangleShape_setPosition(iteminv[i]->item->rectshape, iteminv[i]->item->pos);
    }
    init_item_enum(iteminv);
}

static void init_place_inv(invplace_t **place)
{
    sfVector2f pos = {100, 275};
    sfIntRect rect_spr = {0, 0, 0, 0};

    for (int i = 0; i != 8; i++) {
        place[i] = malloc(sizeof(invplace_t));
        place[i]->is_fill = sfFalse;
        place[i]->id = i;
        place[i]->is_occup = sfFalse;
        place[i]->rect = sfRectangleShape_create();
        place[i]->pos = pos;
        place[i]->basic = rect_spr;
        place[i]->equip = rect_spr;
        place[i]->equip.left += rect_spr.width;
        if (pos.x >= 340) {
            pos.y = 375;
            pos.x = 100;
        } else
            pos.x += 90;
        init_place_values(place[i]);
    }
    place[8] = NULL;
}

static void init_equip_inv(invplace_t **equip)
{
    sfIntRect rect_spr = {0, 0, 0, 0};
    equip[0] = malloc(sizeof(invplace_t));
    equip[1] = malloc(sizeof(invplace_t));
    equip[2] = malloc(sizeof(invplace_t));
    equip[3] = malloc(sizeof(invplace_t));
    equip[0]->pos = (sfVector2f){900, 240};
    equip[3]->pos = (sfVector2f){900, 440};
    equip[1]->pos = (sfVector2f){850, 340};
    equip[2]->pos = (sfVector2f){950, 340};
    for (int i = 0; i != 4; i++) {
        equip[i]->is_fill = sfFalse;
        equip[i]->id = i;
        equip[i]->is_occup = sfFalse;
        equip[i]->rect = sfRectangleShape_create();
        //equip[i]->texture = sfTexturecreatefromfile();
        equip[i]->basic = rect_spr;
        equip[i]->equip = rect_spr;
        equip[i]->equip.left += rect_spr.width;
        init_place_values(equip[i]);
    }
    equip[4] = NULL;
}

void init_equip_item(equip_item_t **itemequip)
{
    itemequip[0] = malloc(sizeof(invplace_t));
    itemequip[1] = malloc(sizeof(invplace_t));
    itemequip[2] = malloc(sizeof(invplace_t));
    itemequip[3] = malloc(sizeof(invplace_t));
    itemequip[0]->item = creat_item(none, (sfIntRect){0, 0, 0, 0} ,(sfVector2f){900, 240}, sfTexture_createFromFile("assets/textures/spritesheet.png", NULL));
    itemequip[1]->item = creat_item(none, (sfIntRect){0, 0, 0, 0} ,(sfVector2f){850, 340}, sfTexture_createFromFile("assets/textures/spritesheet.png", NULL));
    itemequip[2]->item = creat_item(none, (sfIntRect){0, 0, 0, 0} ,(sfVector2f){950, 340}, sfTexture_createFromFile("assets/textures/spritesheet.png", NULL));
    itemequip[3]->item = creat_item(none, (sfIntRect){0, 0, 0, 0} ,(sfVector2f){900, 440}, sfTexture_createFromFile("assets/textures/spritesheet.png", NULL));
    for (int i = 0; i != 4; i++) {

        itemequip[i]->nbr = 0;
        itemequip[i]->max = 1;
        itemequip[i]->item_id = -1;
        sfRectangleShape_setPosition(itemequip[i]->item->rectshape, itemequip[i]->item->pos);
    }
    itemequip[4] = NULL;
}

void init_inv(game_t *game)//, sfTexture *Texture)
{
    game->inv.all_fill = sfFalse;
    game->inv.is_move = sfFalse;
    game->inv.place = malloc(sizeof(invplace_t*) * (8 + 1));
    game->inv.equip = malloc(sizeof(invplace_t*) * (4 + 1));
    game->inv.itemequip = malloc(sizeof(equip_item_t*) * (4 + 1));
    game->inv.iteminv = malloc(sizeof(inv_item_t*) * (8 + 1));
    init_place_inv(game->inv.place);
    init_equip_inv(game->inv.equip);
    init_equip_item(game->inv.itemequip);
    init_iteminv_inv(game->inv.iteminv);
}
