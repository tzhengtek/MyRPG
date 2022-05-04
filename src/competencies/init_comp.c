/*
** EPITECH PROJECT, 2022
** init_comp.c
** File description:
** init_comp
*/

#include "rpg.h"
#include "stdlib.h"

comp_t **init_damage_comp(void)
{
    comp_t **damage = malloc(sizeof(comp_t*) * 6);

    dmg_comp_cost_one_tow(damage);
    dmg_comp_cost_three_four(damage);
    dmg_comp_cost_five(damage);
    damage[5] = NULL;
    return damage;
}

comp_t **init_tank_comp(void)
{
    comp_t **tank = malloc(sizeof(comp_t*) * 6);

    tank_comp_cost_one_tow(tank);
    tank_comp_cost_three_four(tank);
    tank_comp_cost_five(tank);
    tank[5] = NULL;
    return tank;
}

comp_t **init_get_comp_buf(void)
{
    comp_t **special = malloc(sizeof(comp_t*) * 6);

    special_comp_cost_one_tow(special);
    special_comp_cost_three_four(special);
    special_comp_cost_five(special);
    special[5] = NULL;
    return special;
}
