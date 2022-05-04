/*
** EPITECH PROJECT, 2022
** tank_comp.c
** File description:
** init_tank_comp
*/

#include "rpg.h"
#include "my.h"

void tank_comp_cost_one_tow(comp_t **tank)
{
    tank[0] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){350, 200});
    tank[0]->comp_carac = display_comp;
    tank[0]->cost_pc = 1;
    tank[0]->type = my_strdup("tank");
    tank[0]->hp = 10;
    tank[0]->get_comp = get_comp_buf;
    tank[1] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){450, 300});
    tank[1]->comp_carac = display_comp;
    tank[1]->cost_pc = 2;
    tank[1]->type = my_strdup("tank");
    tank[1]->shield = 5;
    tank[1]->get_comp = get_comp_buf;
}

void tank_comp_cost_three_four(comp_t **tank)
{
    tank[2] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){350, 400});
    tank[2]->comp_carac = display_comp;
    tank[2]->cost_pc = 3;
    tank[2]->type = my_strdup("tank");
    tank[2]->hp = 20;
    tank[2]->get_comp = get_comp_buf;
    tank[3] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){450, 500});
    tank[3]->comp_carac = display_comp;
    tank[3]->cost_pc = 4;
    tank[3]->hp = 20;
    tank[3]->shield = 5;
    tank[3]->type = my_strdup("tank");
    tank[3]->get_comp = get_comp_buf;
}

void tank_comp_cost_five(comp_t **tank)
{
    tank[4] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){350, 600});
    tank[4]->comp_carac = display_comp;
    tank[4]->cost_pc = 5;
    tank[4]->hp = 50;
    tank[4]->shield = 10;
    tank[4]->type = my_strdup("tank");
    tank[4]->get_comp = get_comp_buf;
}
