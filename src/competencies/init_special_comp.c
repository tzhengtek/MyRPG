/*
** EPITECH PROJECT, 2022
** init_special_comp.c
** File description:
** init_special_comp
*/

#include "rpg.h"
#include "my.h"

void special_comp_cost_one_tow(comp_t **special)
{
    special[0] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){600, 200});
    special[0]->comp_carac = display_comp;
    special[0]->cost_pc = 1;
    special[0]->max_stamina = 10;
    special[0]->get_comp = get_comp_buf;
    special[0]->type = my_strdup("special");
    special[1] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){700, 300});
    special[1]->comp_carac = display_comp;
    special[1]->cost_pc = 2;
    special[1]->speed = 1;
    special[1]->get_comp = get_comp_buf;
    special[1]->type = my_strdup("special");
}

void special_comp_cost_three_four(comp_t **special)
{
    special[2] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){600, 400});
    special[2]->comp_carac = display_comp;
    special[2]->cost_pc = 3;
    special[2]->max_stamina = 20;
    special[2]->get_comp = get_comp_buf;
    special[2]->type = my_strdup("special");
    special[3] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){700, 500});
    special[3]->comp_carac = display_comp;
    special[3]->cost_pc = 4;
    special[3]->max_stamina = 20;
    special[3]->get_comp = get_comp_buf;
    special[3]->type = my_strdup("special");
}

void special_comp_cost_five(comp_t **special)
{
    special[4] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){600, 600});
    special[4]->comp_carac = display_comp;
    special[4]->cost_pc = 5;
    special[4]->speed = 1;
    special[4]->max_stamina = 50;
    special[4]->get_comp = get_comp_buf;
    special[4]->type = my_strdup("special");
}
