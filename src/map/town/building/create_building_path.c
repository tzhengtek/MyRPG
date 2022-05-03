/*
** EPITECH PROJECT, 2022
** create_building_path.c
** File description:
** create_building_path
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

static int difference_sign(int value1, int value2)
{
    if (value1 < value2)
        return 1;
    return -1;
}

static void condition_create_path_x
(sfVector2i **center_pos, sfVector2i door_pos, int **bg)
{
    int center_index = return_index_center(center_pos, door_pos);
    int cond_x = door_pos.x != center_pos[center_index]->x;
    int cond_y = door_pos.y != center_pos[center_index]->y;
    int cond_ground = bg[door_pos.y][door_pos.x] != DIRT;
    int value_x = difference_sign(door_pos.x, center_pos[center_index]->x);
    int value_y = difference_sign(door_pos.y, center_pos[center_index]->y);

    for (; cond_x && cond_ground; door_pos.x += value_x) {
        cond_x = door_pos.x != center_pos[center_index]->x;
        cond_ground = bg[door_pos.y][door_pos.x] != DIRT;
        bg[door_pos.y][door_pos.x] = DIRT;
    }
    for (; cond_y && cond_ground; door_pos.y += value_y) {
        cond_y = door_pos.y != center_pos[center_index]->y;
        cond_ground = bg[door_pos.y][door_pos.x] != DIRT;
        bg[door_pos.y][door_pos.x] = DIRT;
    }
}

static void condition_create_path_y
(sfVector2i **center_pos, sfVector2i door_pos, int **bg)
{
    int center_index = return_index_center(center_pos, door_pos);
    int cond_x = door_pos.x != center_pos[center_index]->x;
    int cond_y = door_pos.y != center_pos[center_index]->y;
    int cond_ground = bg[door_pos.y][door_pos.x] != DIRT;
    int value_x = difference_sign(door_pos.x, center_pos[center_index]->x);
    int value_y = difference_sign(door_pos.y, center_pos[center_index]->y);

    for (; cond_y && cond_ground; door_pos.y += value_y) {
        cond_y = door_pos.y != center_pos[center_index]->y;
        cond_ground = bg[door_pos.y][door_pos.x] != DIRT;
        bg[door_pos.y][door_pos.x] = DIRT;
    }
    for (; cond_x && cond_ground; door_pos.x += value_x) {
        cond_x = door_pos.x != center_pos[center_index]->x;
        cond_ground = bg[door_pos.y][door_pos.x] != DIRT;
        bg[door_pos.y][door_pos.x] = DIRT;
    }
}

void create_path_to_center
(int **building, sfVector2i **center_pos, sfVector2i pos, int **bg)
{
    int size_x = nb_line_int(building);
    int size_y = my_intlen(building[0], END_INT);
    sfVector2i door_pos = {pos.x + (size_x / 2) - 1, pos.y + size_y};
    int center_index = return_index_center(center_pos, door_pos);
    int diff_x = abs(pos.x - center_pos[center_index]->x);
    int diff_y = abs(pos.y - center_pos[center_index]->y);

    if (diff_x < diff_y)
        condition_create_path_x(center_pos, door_pos, bg);
    else
        condition_create_path_y(center_pos, door_pos, bg);
}
