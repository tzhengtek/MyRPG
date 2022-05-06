/*
** EPITECH PROJECT, 2022
** intersection_road.c
** File description:
** intersection_road
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"

int random_tiles(int road, int diff)
{
    int random = rand() % 100;
    int random2 = 0;

    if (random < 61)
        return road;
    else {
        random2 = rand() % diff;
        return road + random2;
    }
}

static void cross_intersection(int *nb, layer_t *layer, int x, int y)
{
    if (my_intlen(nb, END_INT) == 4)
        layer->bg[y][x] = CROSS_ROAD;
}

static int check_direction(int *nb, int dir_1, int dir_2)
{
    int cond1 = nb[0] == dir_1 && nb[1] == dir_2;
    int cond2 = nb[0] == dir_2 && nb[1] == dir_1;

    if (cond1 || cond2)
        return 1;
    return 0;
}

static void angle_intersection(int *nb, layer_t *layer, int x, int y)
{
    if (my_intlen(nb, END_INT) == 2) {
        if (check_direction(nb, dir_up, dir_left) == 1)
            layer->bg[y][x] = random_tiles(DOWN_RIGHT_ROAD, DIFF_TILES_ROAD);
        if (check_direction(nb, dir_up, dir_right) == 1)
            layer->bg[y][x] = random_tiles(DOWN_LEFT_ROAD, DIFF_TILES_ROAD);
        if (check_direction(nb, dir_down, dir_left) == 1)
            layer->bg[y][x] = random_tiles(UP_RIGHT_ROAD, DIFF_TILES_ROAD);
        if (check_direction(nb, dir_down, dir_right) == 1)
            layer->bg[y][x] = random_tiles(UP_LEFT_ROAD, DIFF_TILES_ROAD);
    }
}

static void double_angle_intersection(int *nb, layer_t *layer, int x, int y)
{
    int value = 0;
    if (my_intlen(nb, END_INT) == 3) {
        for (int i = 0; nb[i] != END_INT; i++)
            value += nb[i];
        if (value == 3)
            layer->bg[y][x] = random_tiles(T_LEFT_ROAD, DIFF_TILES_ROAD);
        if (value == 4)
            layer->bg[y][x] = random_tiles(T_RIGHT_ROAD, DIFF_TILES_ROAD);
        if (value == 6)
            layer->bg[y][x] = random_tiles(T_DOWN_ROAD, DIFF_TILES_ROAD);
        if (value == 5)
            layer->bg[y][x] = random_tiles(T_UP_ROAD, DIFF_TILES_ROAD);
    }
}

void place_intersection_path(layer_t *layer, int x, int y)
{
    int *nb = NULL;

    if (layer->bg[y][x] != -1) {
        nb = list_dir(layer->bg, x, y);
        cross_intersection(nb, layer, x, y);
        angle_intersection(nb, layer, x, y);
        double_angle_intersection(nb, layer, x, y);
        free(nb);
    }
}
