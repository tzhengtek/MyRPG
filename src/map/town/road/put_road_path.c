/*
** EPITECH PROJECT, 2022
** put_road_path.c
** File description:
** put_road_path
*/

#include "macro_layer.h"
#include "map.h"

static linked_t *get_door_position(linked_t *tmp, linked_t *tmp2)
{
    linked_t *door = NULL;
    int value_x = 0;
    int value_y = 0;

    while (tmp != NULL && tmp2 != NULL) {
        value_x = tmp->x + (tmp2->x / 2);
        value_y = tmp->y + tmp2->y - 2;
        door = add_at_pos(door, value_x, value_y, 0);
        tmp = tmp->next;
        tmp2 = tmp2->next;
    }
    return door;
}

static linked_t *check_intersection
(layer_t *layer, sfVector2i *pos, linked_t *door)
{
    if (nb_intersection(layer->bg, pos->x, pos->y, DIRT) > 1)
        door = add_at_pos(door, pos->x, pos->y, 0);
    if (nb_intersection(layer->bg, pos->x, pos->y, DIRT) == 3)
        door = add_at_pos(door, pos->x, pos->y, 0);
    if (nb_intersection(layer->bg, pos->x, pos->y, DIRT) == 0) {
        pos->x = door->x;
        pos->y = door->y;
        door = my_free_list_pos(door, 0);
    }
    return door;
}

static void free_list(linked_t *size, linked_t *house, linked_t *door)
{
    my_freelist(door);
    my_freelist(size);
    my_freelist(house);
}

void place_building_colision(int **colision, linked_t *house, linked_t *size)
{
    linked_t *tmp = house;
    linked_t *tmp2 = size;

    while (tmp != NULL && tmp2 != NULL) {
        for (int i = tmp->y + 2; i < tmp->y + tmp2->y; i++) {
            for (int j = tmp->x; j < tmp->x + tmp2->x; j++)
                colision[i][j] = 0;
        }
        tmp = tmp->next;
        tmp2 = tmp2->next;
    }
}

void put_road_path
(linked_t *list_house, linked_t *list_size, layer_t *layer, int **colision)
{
    linked_t *tmp2 = list_size;
    linked_t *tmp = list_house;
    sfVector2i pos;
    linked_t *door = get_door_position(tmp, tmp2);

    pos.x = door->x;
    pos.y = door->y;
    // place_building_colision(colision, list_house, list_size);
    while (check_all_road(layer->bg) != 0) {
        move_pos(layer->bg, &pos);
        door = check_intersection(layer, &pos, door);
        if (door == NULL)
            break;
    }
    free_list(list_size, list_house, door);
}
