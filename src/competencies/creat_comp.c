/*
** EPITECH PROJECT, 2022
** creat_comp.c
** File description:
** creat_comp
*/

#include "rpg.h"
#include <stdlib.h>

void addcomp(game_t *game)
{
    game->comps.damage = init_damage_comp();
    game->comps.tank = init_tank_comp();
    game->comps.special = init_get_comp_buf();
}

static void init_comp_values(comp_t *comp)
{
    sfRectangleShape_setFillColor(comp->rect, sfRed);
    sfRectangleShape_setPosition(comp->rect, comp->pos);
    sfRectangleShape_setSize(comp->rect, (sfVector2f){40, 40});
    //sfRectangleShape_setTextureRect(boutton->rect, boutton->button);
}

static void init_comp_stat(comp_t *compt)
{
    compt->max_stamina = 0;
    compt->speed = 0;
    compt->hp = 0;
    compt->shield = 0;
    compt->damage1 = 0.0;
    compt->damage2 = 0.0;
    compt->damage3 = 0.0;
}

comp_t *comp_creat(sfRectangleShape *rect, sfIntRect ctrect,
sfVector2f pos)//, sfTexture *Texture)
{
    comp_t *compt = malloc(sizeof(comp_t));

    compt->rect = rect;
    compt->pos = pos;
    //compt->spritesheet = Texture;
    init_comp_stat(compt);
    compt->unavailable = ctrect;
    compt->available = ctrect;
    compt->available.left += ctrect.width;
    compt->taken = ctrect;
    compt->taken.left += ctrect.width * 2;
    compt->is_on = sfFalse;
    compt->is_take = sfFalse;
    // sfRectangleShape_setTexture(rect, Texture, 0);
    init_comp_values(compt);
    sfRectangleShape_setOrigin(compt->rect, (sfVector2f){ctrect.width / 2,
    ctrect.height / 2});
    return compt;
}
