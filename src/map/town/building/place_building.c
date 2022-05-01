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

static void put_building
(layer_t *layer, linked_t *list, int **building, sfVector2i **center_pos)
{
    int size = my_list_size(list);
    int random = (rand() % size) + 1;
    linked_t *tmp = list;
    sfVector2i pos;

    for (int i = 0; i < random - 1; i++)
        tmp = tmp->next;
    pos = (sfVector2i) {tmp->x, tmp->y};
    put_array_in_array(layer->town, building, pos, -2);
    create_path_to_center(building, center_pos, pos, layer->bg);
    put_building_background(layer->bg, building, pos, -2);
}

static int *select_random_building(building_t **stock)
{
    int *select = malloc(sizeof(int) * 2);
    int i = 0;

    for (; stock[i + 1] != NULL; i++);
    select[0] = rand() % i;
    for (i = 0; stock[select[0]]->building[i] != NULL; i++);
    select[1] = rand() % i;
    return select;
}

static linked_t *place_random_pos_building(int **town, sfVector2i size)
{
    linked_t *list = NULL;
    sfVector2i town_pos;

    for (int town_y = 1; town[town_y + size.y] != NULL; town_y++) {
        for (int town_x = 1; town[town_y][town_x + size.x] != -2; town_x++) {
            town_pos = (sfVector2i) {town_x, town_y};
            list = check_random_pos_building(town, town_pos, size, list);
        }
    }
    return list;
}

int random_building(building_t **stock, layer_t *layer, sfVector2i **center)
{
    int *select = select_random_building(stock);
    sfVector2i size = {stock[select[0]]->size[select[1]].x,
    stock[select[0]]->size[select[1]].y};
    linked_t *list = place_random_pos_building(layer->town, size);

    if (list == NULL) {
        free(select);
        return 0;
    }
    put_building(layer, list, stock[select[0]]->building[select[1]], center);
    my_freelist(list);
    free(select);
    return 1;
}
