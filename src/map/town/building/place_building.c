/*
** EPITECH PROJECT, 2022
** place_building.c
** File description:
** place_building
*/

#include <stdlib.h>
#include <math.h>
#include "macro_layer.h"
#include "map.h"
#include "my.h"

static sfVector2i *put_building
(layer_t *layer, linked_t *list, int **building, sfVector2i **center_pos)
{
    int size = my_list_size(list);
    int random = (rand() % size) + 1;
    linked_t *tmp = list;
    sfVector2i *pos = malloc(sizeof(sfVector2i));

    for (int i = 0; i < random - 1; i++)
        tmp = tmp->next;
    pos->x = tmp->x;
    pos->y = tmp->y;
    put_array_in_array(layer->town, building, *pos, END_INT);
    create_path_to_center(building, center_pos, *pos, layer->bg);
    return pos;
}

static linked_t *place_random_pos_building(int **town, sfVector2i size)
{
    linked_t *list = NULL;
    sfVector2i town_pos;
    int town_y = 1;
    int town_x = 1;

    for (; town[town_y + size.y] != NULL; town_y++) {
        for (town_x = 1; town[town_y][town_x + size.x] != END_INT; town_x++) {
            town_pos = (sfVector2i) {town_x, town_y};
            list = check_random_pos_building(town, town_pos, size, list);
        }
    }
    return list;
}

sfVector2i *random_building
(building_t **stock, layer_t *layer, sfVector2i **center, int *select)
{
    sfVector2i size = {stock[select[0]]->size[select[1]].x,
    stock[select[0]]->size[select[1]].y};
    linked_t *list = place_random_pos_building(layer->town, size);
    sfVector2i *pos = NULL;

    if (list == NULL)
        return pos;
    pos = put_building
            (layer, list, stock[select[0]]->building[select[1]], center);
    my_freelist(list);
    return pos;
}
