/*
** EPITECH PROJECT, 2022
** put_border_map.c
** File description:
** put_border_map
*/

#include "macro_layer.h"
#include "map.h"

static void condition_put_border_colision
(bool **map, sfVector2i size, int i, int j)
{
    if ((i >= 0 && i < LIMIT_Y) || (i >= size.y - LIMIT_Y && i < size.y))
        map[i][j] = true;
    if ((j >= 0 && j < LIMIT_X) || (j >= size.x - LIMIT_X && j < size.x))
        map[i][j] = true;
}

static void condition_put_border_map(int **map, sfVector2i size, int i, int j)
{
    if ((i >= 0 && i < LIMIT_Y) || (i >= size.y - LIMIT_Y && i < size.y))
        map[i][j] = DIRT;
    if ((j >= 0 && j < LIMIT_X) || (j >= size.x - LIMIT_X && j < size.x))
        map[i][j] = DIRT;
}

void put_border_colision(bool **map, sfVector2i size)
{
    for (int i = 0; i < size.y; i++) {
        for (int j = 0; j < size.x; j++)
            condition_put_border_colision(map, size, i, j);
    }
}

void put_border_final_map(int **map, int limit, sfVector2i size)
{
    for (int i = 0; map[i] != NULL; i++) {
        for (int j = 0; map[i][j] != limit; j++)
            condition_put_border_map(map, size, i, j);
    }
}
