/*
** EPITECH PROJECT, 2022
** place_building.c
** File description:
** place_building
*/

#include <stdlib.h>
#include <math.h>
#include "map.h"
#include "my.h"

void put_building_background
(int **bg, int **building, sfVector2i pos, int limit)
{
    int size_x = nb_line_int(building);
    int size_y = my_strlen_int(building[0], limit);

    for (int i = pos.y; i < pos.y + size_x; i++) {
        for (int j = pos.x; j < pos.x + size_y; j++)
            bg[i][j] = 96;
    }
}

int euclidean_distance(sfVector2i pos1, sfVector2i pos2)
{
    return sqrtf(powf(pos1.x - pos2.x, 2) + powf(pos1.y - pos2.y, 2));
}

int return_index_center_pos(sfVector2i **center_pos, sfVector2i door_pos)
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

void create_path_to_center
(int **building, sfVector2i **center_pos, sfVector2i pos, int **town)
{
    int size_x = nb_line_int(building);
    int size_y = my_strlen_int(building[0], -2);
    sfVector2i door_pos = {pos.x + (size_x / 2) - 1, pos.y + size_y + 2};
    int center_index = return_index_center_pos(center_pos, door_pos);
    int diff_x = abs(pos.x - center_pos[center_index]->x);
    int diff_y = abs(pos.y - center_pos[center_index]->y);

    if (diff_x < diff_y) {
        if (door_pos.x < center_pos[center_index]->x) {
            for (; door_pos.x != center_pos[center_index]->x; door_pos.x++)
                town[door_pos.y][door_pos.x] = 96;
        } else {
            for (; door_pos.x != center_pos[center_index]->x; door_pos.x--)
                town[door_pos.y][door_pos.x] = 96;
        }
        if (door_pos.y > center_pos[center_index]->y) {
            for (; door_pos.y != center_pos[center_index]->y; door_pos.y--)
                town[door_pos.y][door_pos.x] = 96;
        } else
            for (; door_pos.y != center_pos[center_index]->y; door_pos.y++)
                town[door_pos.y][door_pos.x] = 96;
    } else {
        if (door_pos.y > center_pos[center_index]->y) {
            for (; door_pos.y != center_pos[center_index]->y; door_pos.y--)
                town[door_pos.y][door_pos.x] = 96;
        } else
            for (; door_pos.y != center_pos[center_index]->y; door_pos.y++)
                town[door_pos.y][door_pos.x] = 96;
        if (door_pos.x < center_pos[center_index]->x) {
            for (; door_pos.x != center_pos[center_index]->x; door_pos.x++)
                town[door_pos.y][door_pos.x] = 96;
        } else {
            for (; door_pos.x != center_pos[center_index]->x; door_pos.x--)
                town[door_pos.y][door_pos.x] = 96;
        }
    }
    my_printf("POS[%d] %d  %d\n", center_index, center_pos[center_index]->y, center_pos[center_index]->x);
}

static void put_random_building
(int **town, linked_t *list, int **building, sfVector2i **center_pos)
{
    int size = my_list_size(list);
    int random = (rand() % size) + 1;
    linked_t *tmp = list;
    sfVector2i pos;

    for (int i = 0; i < random - 1; i++)
        tmp = tmp->next;
    pos = (sfVector2i) {tmp->x, tmp->y};
    put_array_in_array(town, building, pos, -2);
    // create_path_to_center(building, center_pos, pos, town);
    // put_building_background(bg, building, pos, -2);
}

static int check_random_pos_condition(int **town, sfVector2i pos, int i, int j)
{
    if (town[pos.y + i][pos.x + j] != -1)
        return 1;
    return 0;
}

static linked_t *check_random_pos_building
(int **town, sfVector2i pos, sfVector2i size, linked_t *list)
{
    int count = 0;

    for (int i = 0; i < size.y; i++) {
        for (int j = 0; j < size.x; j++)
            count += check_random_pos_condition(town, pos, i, j);
    }
    if (count == 0)
        list = add_at_pos(list, pos.x, pos.y, 0);
    return list;
}

int *select_random_building(building_t **stock)
{
    int *select = malloc(sizeof(int) * 2);
    int i = 0;

    for (; stock[i + 1] != NULL; i++);
    select[0] = rand() % i;
    for (i = 0; stock[select[0]]->building[i] != NULL; i++);
    select[1] = rand() % i;
    return select;
}

linked_t *place_random_pos_building(int **town, sfVector2i size)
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

int random_building(building_t **stock, int **town, sfVector2i **center_pos)
{
    int *select = select_random_building(stock);
    sfVector2i size = {stock[select[0]]->size[select[1]].x,
    stock[select[0]]->size[select[1]].y};
    linked_t *list = place_random_pos_building(town, size);

    if (list == NULL) {
        free(select);
        return 0;
    }
    put_random_building(town, list, stock[select[0]]->building[select[1]], center_pos);
    my_freelist(list);
    free(select);
    return 1;
}

