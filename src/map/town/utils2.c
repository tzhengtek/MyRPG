/*
** EPITECH PROJECT, 2022
** utils.c
** File description:
** utils
*/

#include <stdlib.h>
#include <stdbool.h>
#include "macro_layer.h"
#include "map.h"

bool **create_bool_array(int x, int y, sfBool content)
{
    bool **array = malloc(sizeof(bool *) * y);

    for (int i = 0; i < y; i++)
        array[i] = malloc(sizeof(bool) * x);
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; j++)
            array[i][j] = content;
    }
    return array;
}

int *get_select_center_building(building_t **stock)
{
    int i = 0;
    int *select = malloc(sizeof(int) * 2);

    select[0] = 1;
    for (; stock[select[0]]->building[i] != NULL; i++);
    select[1] = rand() % i;
    return select;
}

void replace_center_background
(int *select, building_t **stock, sfVector2i *pos, int **bg)
{
    int size_x = stock[select[0]]->size[select[1]].x;
    int size_y = stock[select[0]]->size[select[1]].y;
    sfVector2i position = {pos->x - (size_x / 2), pos->y - (size_y / 2)};

    for (int i = position.y - 1; i < position.y + size_y + 1; i++) {
        for (int j = position.x - 1; j < position.x + size_x + 1; j++)
            bg[i][j] = random_tiles(DIRT, DIFF_TILES_ROAD);
    }
}

void put_bool_in_bool
(bool **dest, bool **src, sfVector2i pos, sfVector2i limit)
{
    for (int i = 0; i < limit.y; i++) {
        for (int j = 0; j < limit.x; j++)
            dest[i + pos.y][j + pos.x] = src[i][j];
    }
}
