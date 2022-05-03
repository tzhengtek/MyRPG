/*
** EPITECH PROJECT, 2022
** check_building_pos.c
** File description:
** check_building_pos
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

linked_t *get_all_building_possible(building_t **stock)
{
    linked_t *list = NULL;

    for (int i = 0; stock[i] != NULL; i++) {
        for (int j = 0; stock[i]->building[j] != NULL; j++)
            list = add_at_pos(list, j, i, 0);
    }
    my_putlist(list);
    return list;
}

static void condition_border_building(int **town, int i, int j)
{
    if (town[i][j] == -1)
        town[i][j] = DIRT;
}

void put_border_building(sfVector2i pos, sfVector2i size, int **town)
{
    for (int i = pos.y - 1; i < pos.y + size.y + 2; i++) {
        for (int j = pos.x - 2; j < pos.x + size.x + 2; j++)
            condition_border_building(town, i, j);
    }
}

static int check_random_pos_condition(int **town, sfVector2i pos, int i, int j)
{
    if (town[pos.y + i][pos.x + j] != -1)
        return 1;
    return 0;
}

linked_t *check_random_pos_building
(int **town, sfVector2i pos, sfVector2i size, linked_t *list)
{
    int count = 0;

    for (int i = 0; i < size.y; i++) {
        for (int j = 0; j < size.x; j++)
            count += check_random_pos_condition(town, pos, i, j);
    }
    if (count == 0)
        list = add_at_pos(list, pos.x, pos.y, 0);
    return list;
}
