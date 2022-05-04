/*
** EPITECH PROJECT, 2022
** intersection_road.c
** File description:
** intersection_road
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"

static int nb_intersection_x_different
(int **bg, sfVector2i pos, int count, int value)
{
    if (pos.x > 0) {
        if (bg[pos.y][pos.x - 1] != value)
            count++;
    }
    if (pos.x < SIZE_MAP_X - 1) {
        if (bg[pos.y][pos.x + 1] != value)
            count++;
    }
    return count;
}

static int nb_intersection_different(int **bg, int x, int y, int value)
{
    int count = 0;

    if (y > 0) {
        if (bg[y - 1][x] != value)
            count++;
    }
    if (y < SIZE_MAP_Y - 1) {
        if (bg[y + 1][x] != value)
            count++;
    }
    return nb_intersection_x_different(bg, (sfVector2i) {x, y}, count, value);
}

static int *list_dir_y(int **bg, sfVector2i pos, count_t stock)
{
    if (pos.x > 0) {
        if (bg[pos.y][pos.x - 1] != -1) {
            stock.list[stock.index] = dir_left;
            stock.index++;
        }
    }
    if (pos.x < SIZE_MAP_X - 1) {
        if (bg[pos.y][pos.x + 1] != -1) {
            stock.list[stock.index] = dir_right;
            stock.index++;
        }
    }
    return stock.list;
}

int *list_dir(int **bg, int x, int y)
{
    int count = nb_intersection_different(bg, x, y, -1);
    count_t stock;

    stock.list = malloc(sizeof(int) * (count + 1));
    stock.index = 0;
    stock.list[count] = END_INT;
    if (y > 0) {
        if (bg[y - 1][x] != -1) {
            stock.list[stock.index] = dir_up;
            stock.index++;
        }
    }
    if (y < SIZE_MAP_Y - 1) {
        if (bg[y + 1][x] != -1) {
            stock.list[stock.index] = dir_down;
            stock.index++;
        }
    }
    return list_dir_y(bg, (sfVector2i) {x, y}, stock);
}
