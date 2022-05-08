/*
** EPITECH PROJECT, 2022
** put_road_path.c
** File description:
** put_road_path
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"

static int nb_intersection_x(int **bg, sfVector2i pos, int count, int value)
{
    if (pos.x > 0) {
        if (bg[pos.y][pos.x - 1] == value)
            count++;
    }
    if (pos.x < SIZE_MAP_X - 1) {
        if (bg[pos.y][pos.x + 1] == value)
            count++;
    }
    return count;
}

int nb_intersection(int **bg, int x, int y, int value)
{
    int count = 0;

    if (y > 0) {
        if (bg[y - 1][x] == value)
            count++;
    }
    if (y < SIZE_MAP_Y - 1) {
        if (bg[y + 1][x] == value)
            count++;
    }
    return nb_intersection_x(bg, (sfVector2i) {x, y}, count, value);
}

static int move_pos_advance(int **bg, sfVector2i *pos)
{
    if (pos->x < SIZE_MAP_X - 1) {
        if (bg[pos->y][pos->x + 1] == DIRT) {
            bg[pos->y][pos->x] = random_tiles(HORI_ROAD, DIFF_TILES_ROAD);
            pos->x++;
            return 1;
        }
    }
    if (pos->y < SIZE_MAP_Y - 1) {
        if (bg[pos->y + 1][pos->x] == DIRT) {
            bg[pos->y][pos->x] = random_tiles(VERTI_ROAD, DIFF_TILES_ROAD);
            pos->y++;
            return 1;
        }
    }
    return 0;
}

static int move_pos_back(int **bg, sfVector2i *pos)
{
    if (pos->x > 0) {
        if (bg[pos->y][pos->x - 1] == DIRT) {
            bg[pos->y][pos->x] = random_tiles(HORI_ROAD, DIFF_TILES_ROAD);
            pos->x--;
            return 1;
        }
    }
    if (pos->y > 0) {
        if (bg[pos->y - 1][pos->x] == DIRT) {
            bg[pos->y][pos->x] = random_tiles(VERTI_ROAD, DIFF_TILES_ROAD);
            pos->y--;
            return 1;
        }
    }
    return 0;
}

void move_pos(int **bg, sfVector2i *pos)
{
    if (move_pos_advance(bg, pos) == 0)
        move_pos_back(bg, pos);
}
