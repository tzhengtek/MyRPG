/*
** EPITECH PROJECT, 2022
** init_dmg_comp.c
** File description:
** init_dmg_comp
*/

#include "rpg.h"
#include "my.h"

void dmg_comp_cost_one_tow(comp_t **damage)
{
    damage[0] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){100, 200});
    damage[0]->comp_carac = display_comp;
    damage[0]->get_comp = get_comp_buf;
    damage[0]->damage1 = 5.00;
    damage[0]->cost_pc = 1;
    damage[0]->type = my_strdup("damage");
    damage[1] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){200, 300});
    damage[1]->comp_carac = display_comp;
    damage[1]->get_comp = get_comp_buf;
    damage[1]->damage2 = 7.00;
    damage[1]->cost_pc = 2;
    damage[1]->type = my_strdup("damage");
}

void dmg_comp_cost_three_four(comp_t **damage)
{
    damage[2] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){100, 400});
    damage[2]->comp_carac = display_comp;
    damage[2]->get_comp = get_comp_buf;
    damage[2]->damage3 = 9.00;
    damage[2]->cost_pc = 3;
    damage[2]->type = my_strdup("damage");
    damage[3] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){200, 500});
    damage[3]->comp_carac = display_comp;
    damage[3]->get_comp = get_comp_buf;
    damage[3]->damage1 = 5.00;
    damage[3]->damage2 = 5.00;
    damage[3]->damage3 = 5.00;
    damage[3]->cost_pc = 4;
    damage[3]->type = my_strdup("damage");
}

void dmg_comp_cost_five(comp_t **damage)
{
    damage[4] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){100, 600});
    damage[4]->comp_carac = display_comp;
    damage[4]->get_comp = get_comp_buf;
    damage[4]->damage1 = 10.00;
    damage[4]->damage2 = 10.00;
    damage[4]->damage3 = 10.00;
    damage[4]->cost_pc = 5;
    damage[4]->type = my_strdup("damage");
}
