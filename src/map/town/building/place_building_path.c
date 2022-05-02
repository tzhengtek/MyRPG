/*
** EPITECH PROJECT, 2022
** place_building_path.c
** File description:
** place_building_path
*/

#include <math.h>
#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"
#include "my.h"

static int euclidean_distance(sfVector2i pos1, sfVector2i pos2)
{
    return sqrtf(powf(pos1.x - pos2.x, 2) + powf(pos1.y - pos2.y, 2));
}

int return_index_center(sfVector2i **center_pos, sfVector2i door_pos)
{
    double save = euclidean_distance(*center_pos[0], door_pos);
    double distance = 0;
    int index = 0;

    for (int i = 1; center_pos[i] != NULL; i++) {
        distance = euclidean_distance(*center_pos[i], door_pos);
        if (distance < save) {
            index = i;
            save = distance;
        }
    }
    return index;
}

sfVector2i **get_center_building_path
(building_t **stock, sfVector2i *center, int *select)
{
    sfVector2i **list = malloc(sizeof(sfVector2i *) * 5);
    int size_x = stock[select[0]]->size[select[1]].x / 2;
    int size_y = stock[select[0]]->size[select[1]].y / 2;

    list[0] = create_vector(center->x, center->y - size_y - 2);
    list[1] = create_vector(center->x + size_x + 2, center->y);
    list[2] = create_vector(center->x, center->y  + size_y + 1);
    list[3] = create_vector(center->x - size_x - 2, center->y);
    list[4] = NULL;
    return list;
}
