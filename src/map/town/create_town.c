/*
** EPITECH PROJECT, 2022
** generate_town.c
** File description:
** generate_town
*/

#include <stdint.h>
#include <stdlib.h>
#include <dirent.h>
#include <SFML/System/Export.h>
#include "map.h"
#include "my.h"
#include "macro_layer.h"

void print_map(int **array, int line, int cols)
{
    for (int i = 0; i < line; i++) {
        for (int j = 0; j < cols; j++)
            my_printf("%d ", array[i][j]);
        my_printf("\n");
    }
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

void create_window_building(layer_t *layer)
{
    tile_t ***obj = create_object_layer(layer);

    create_video_better_than_mathieu(obj);
    free_object(obj);
}

int check_all_road(int **bg)
{
    for (int i = 0; bg[i] != NULL; i++) {
        for (int j = 0; bg[i][j] != END_INT; j++) {
            if (bg[i][j] == DIRT)
                return 1;
        }
    }
    return 0;
}

int nb_intersection2(int **bg, int x, int y, int count)
{
    if (x > 0) {
        if (bg[y][x - 1] == DIRT)
            count++;
    }
    if (x < SIZE_MAP_X - 1) {
        if (bg[y][x + 1] == DIRT)
            count++;
    }
    return count;
}

int     nb_intersection(int **bg, int x, int y)
{
    int count = 0;

    if (y > 0) {
        if (bg[y - 1][x] == DIRT)
            count++;
    }
    if (y < SIZE_MAP_Y - 1) {
        if (bg[y + 1][x] == DIRT)
            count++;
    }
    return nb_intersection2(bg, x, y, count);
}

int move_pos_advance(int **bg, sfVector2i *pos)
{
    if (pos->x < SIZE_MAP_X - 1) {
        if (bg[pos->y][pos->x + 1] == DIRT) {
            bg[pos->y][pos->x] = HORI_ROAD;
            pos->x++;
            return 1;
        }
    }
    if (pos->y < SIZE_MAP_Y - 1) {
        if (bg[pos->y + 1][pos->x] == DIRT) {
            bg[pos->y][pos->x] = VERTI_ROAD;
            pos->y++;
            return 1;
        }
    }
    return 0;
}

int move_pos_back(int **bg, sfVector2i *pos)
{
    if (pos->x > 0) {
        if (bg[pos->y][pos->x - 1] == DIRT) {
            bg[pos->y][pos->x] = HORI_ROAD;
            pos->x--;
            return 1;
        }
    }
    if (pos->y > 0) {
        if (bg[pos->y - 1][pos->x] == DIRT) {
            bg[pos->y][pos->x] = VERTI_ROAD;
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

int nb_list_dir2(int **bg, int x, int y, int count)
{
    if (x > 0) {
        if (bg[y][x - 1] != -1)
            count++;
    }
    if (x < SIZE_MAP_X - 1) {
        if (bg[y][x + 1] != -1)
            count++;
    }
    return count;
}

int nb_list_dir(int **bg, int x, int y)
{
    int count = 0;

    if (y > 0) {
        if (bg[y - 1][x] != -1)
            count++;
    }
    if (y < SIZE_MAP_Y - 1) {
        if (bg[y + 1][x] != -1)
            count++;
    }
    return nb_list_dir2(bg, x, y, count);
}

int *list_dir(int **bg, int x, int y)
{
    int count = nb_list_dir(bg, x, y);
    int *list_dir = malloc(sizeof(int) * (count + 1));
    int index = 0;

    list_dir[count] = END_INT;
    if (y > 0) {
        if (bg[y - 1][x] != -1) {
            list_dir[index] = dir_up;
            index++;
        }
    }
    if (y < SIZE_MAP_Y - 1) {
        if (bg[y + 1][x] != -1) {
            list_dir[index] = dir_down;
            index++;
        }
    }
    if (x > 0) {
        if (bg[y][x - 1] != -1) {
            list_dir[index] = dir_left;
            index++;
        }
    }
    if (x < SIZE_MAP_X - 1) {
        if (bg[y][x + 1] != -1) {
            list_dir[index] = dir_right;
            index++;
        }
    }
    return list_dir;
}

void place_building
(building_t **stock, layer_t *layer, sfVector2i **list)
{
    int random = rand() % (10 - 5 + 1) + 5;
    int *select = NULL;
    linked_t *list_house = NULL;
    linked_t *list_size = NULL;
    sfVector2i *list_pos = NULL;
    sfVector2i *pos = malloc(sizeof(sfVector2i));

    for (int i = 0; i < random; i++) {
        select = select_random_building(stock);
        if ((list_pos = random_building(stock, layer, list, select)) != NULL) {
            list_house = add_at_pos(list_house, list_pos->x, list_pos->y, 0);
            list_size = add_at_pos(list_size, stock[select[0]]->size[select[1]].x, stock[select[0]]->size[select[1]].y, 0);
            free(list_pos);
        }
        free(select);
    }
    linked_t *checkpoint = NULL;
    linked_t *tmp = list_house;
    linked_t *tmp2 = list_size;
    for (; tmp != NULL && tmp2 != NULL; tmp = tmp->next, tmp2 = tmp2->next)
        checkpoint = add_at_pos(checkpoint, tmp->x + (tmp2->x / 2), tmp->y + tmp2->y - 2, 0);
    pos->x = checkpoint->x;
    pos->y = checkpoint->y;

    while (check_all_road(layer->bg) != 0) {
        move_pos(layer->bg, pos);
        if (nb_intersection(layer->bg, pos->x, pos->y) > 1)
            checkpoint = add_at_pos(checkpoint, pos->x, pos->y, 0);
        if (nb_intersection(layer->bg, pos->x, pos->y) == 3)
            checkpoint = add_at_pos(checkpoint, pos->x, pos->y, 0);
        if (nb_intersection(layer->bg, pos->x, pos->y) == 0) {
            pos->x = checkpoint->x;
            pos->y = checkpoint->y;
            checkpoint = my_free_list_pos(checkpoint, 0);
        }
        if (checkpoint == NULL)
            break;
    }
    int *nb = NULL;
    int value = 0;
    for (int y = 0; layer->bg[y] != NULL; y++) {
        for (int x = 0; layer->bg[y][x] != END_INT; x++) {
            if (layer->bg[y][x] != -1) {
                nb = list_dir(layer->bg, x, y);
                value = 0;
                if (my_intlen(nb, END_INT) == 4)
                    layer->bg[y][x] = CROSS_ROAD;
                if (my_intlen(nb, END_INT) == 2) {
                    if ((nb[0] == dir_up && nb[1] == dir_left) || (nb[1] == dir_up && nb[0] == dir_left))
                        layer->bg[y][x] = DOWN_RIGHT_ROAD;
                    if ((nb[0] == dir_up && nb[1] == dir_right) || (nb[1] == dir_up && nb[0] == dir_right))
                        layer->bg[y][x] = DOWN_LEFT_ROAD;
                    if ((nb[0] == dir_down && nb[1] == dir_left) || (nb[1] == dir_down && nb[0] == dir_left))
                        layer->bg[y][x] = UP_RIGHT_ROAD;
                    if ((nb[0] == dir_down && nb[1] == dir_right) || (nb[1] == dir_down && nb[0] == dir_right))
                        layer->bg[y][x] = UP_LEFT_ROAD;
                }
                if (my_intlen(nb, END_INT) == 3) {
                    for (int i = 0; nb[i] != END_INT; i++)
                        value += nb[i];
                    if (value == 3)
                        layer->bg[y][x] = T_LEFT_ROAD;
                    if (value == 4)
                        layer->bg[y][x] = T_RIGHT_ROAD;
                    if (value == 6)
                        layer->bg[y][x] = T_DOWN_ROAD;
                    if (value == 5)
                        layer->bg[y][x] = T_UP_ROAD;
                }
                free(nb);
            }
        }
    }


    // my_printf("%d   %d\n", all_pos->y, all_pos->x);
    // my_putarr_int(layer->bg, END_INT);
    my_freelist(list_size);
    my_freelist(list_house);
    free(pos);
    my_freelist(checkpoint);
    my_freelist(checkpoint);
}

void generate_town(void)
{
    // int line = rand() % (100 - 50 + 1) + 50;
    // int cols = rand() % (line - (line - 5) + 1) + (line - 5);
    int line = 44;
    int cols = 80;
    building_t **stock = create_stock();
    layer_t *layer = create_layer(cols, line);
    sfVector2i *center = get_center_town(line, cols);
    sfVector2i **list = NULL;

    if (layer->town == NULL || center == NULL)
        return;
    layer->town[center->y][center->x] = 1;
    list = get_center_building(layer, center, stock);
    place_building(stock, layer, list);
    put_different_layer(layer, line, cols);
    create_window_building(layer);
    free_town(center, layer, stock, list);
}
