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

building_t **create_stock(void)
{
    building_t **stock = malloc(sizeof(building_t *) * 3);

    stock[0] = create_building("house");
    stock[1] = create_building("city_hall");
    stock[2] = NULL;
    return stock;
}

void print_map(int **array, int line, int cols)
{
    for (int i = 0; i < line; i++) {
        for (int j = 0; j < cols; j++)
            my_printf("%d ", array[i][j]);
        my_printf("\n");
    }
}

char *my_strcat(char *dest, char *src)
{
    int size_dest = my_strlen(dest);
    int size_src = my_strlen(src);
    char *str = malloc(sizeof(char) * (size_dest + size_src + 1));
    int i = 0;

    if (str == NULL)
        return NULL;
    for (int j = 0; dest[j] != '\0'; j++) {
        str[i] = dest[j];
        i++;
    }
    for (int j = 0; src[j] != '\0'; j++) {
        str[i] = src[j];
        i++;
    }
    str[i] = '\0';
    return str;
}

tile_t **create_object_from_array(int **array, sfTexture *sp)
{
    map_t map = {
        .map = array,
        .x = 0,
        .y = 0,
        .tmp = 0
    };

    return create_all_object(&map, sp);
}

int **get_background(int **src, int limit, int id_sprite)
{
    int j = 0;
    int index_end = nb_line_int(src);
    int **dest = malloc(sizeof(int *) * (index_end + 1));

    if (dest == NULL)
        return NULL;
    dest[index_end] = NULL;
    for (int i = 0; src[i] != NULL; i++)
        dest[i] = malloc(sizeof(int) * (my_strlen_int(src[i], limit) + 1));
    for (int i = 0; src[i] != NULL; i++) {
        for (j = 0; src[i][j] != limit; j++)
            dest[i][j] = id_sprite;
        dest[i][j] = limit;
    }
    return dest;
}

void create_window_building(int **town, int **bg)
{
    sfTexture *sp = sfTexture_createFromFile("maps/road.png", NULL);
    tile_t ***obj = malloc(sizeof(tile_t **) * 3);

    obj[0] = create_object_from_array(bg, sp);
    obj[1] = create_object_from_array(town, sp);
    obj[2] = NULL;
    create_video_better_than_mathieu(obj);
    for (int i = 0; obj[i] != NULL; i++) {
        for (int j = 0; obj[i][j] != NULL; j++) {
            free_gameobject(obj[i][j]->obj);
            free(obj[i][j]);
        }
        free(obj[i]);
    }
    sfTexture_destroy(sp);
    free(obj);
    for (int i = 0; bg[i] != NULL; i++)
        free(bg[i]);
    free(bg);
}

linked_t *get_all_building_possible(building_t **stock)
{
    linked_t *list = NULL;

    for (int i = 0; stock[i] != NULL; i++) {
        for (int j = 0; stock[i]->building[j] != NULL; j++)
            list = add_at_pos(list, j, i, 0);
    }
    my_putlist(list);
    return list;
}

void condition_border_building(int **town, int i, int j)
{
    if (town[i][j] == -1)
        town[i][j] = 96;
}

void put_border_building(sfVector2i pos, sfVector2i size, int **town)
{
    for (int i = pos.y - 2; i < pos.y + size.y + 2; i++) {
        for (int j = pos.x - 2; j < pos.x + size.x + 2; j++)
            condition_border_building(town, i, j);
    }
}

void put_center_building
(int *select, int **town, sfVector2i *center, building_t **stock)
{
    int size_x = stock[select[0]]->size[select[1]].x;
    int size_y = stock[select[0]]->size[select[1]].y;
    sfVector2i pos = {center->x - (size_x / 2), center->y - (size_y / 2)};

    put_array_in_array(town, stock[select[0]]->building[select[1]], pos, -2);
    put_border_building(pos, (sfVector2i) {size_x, size_y}, town);
}

sfVector2i *create_vector(int x, int y)
{
    sfVector2i *vec = malloc(sizeof(sfVector2i));

    vec->x = x;
    vec->y = y;
    return vec;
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

void put_center_background
(int *select, int **bg, sfVector2i *pos, building_t **stock)
{
    int size_x = stock[select[0]]->size[select[1]].x / 2;
    int size_y = stock[select[0]]->size[select[1]].y / 2;
    sfVector2i position = {pos->x - (size_x / 2), pos->y - (size_y / 2)};

    for (int i = position.y - 2; i < position.y + size_y + 2; i++) {
        for (int j = position.x - 2; j < position.x + size_x + 2; j++)
            bg[i][j] = 96;
    }
}

sfVector2i **get_center_building
(int **town, sfVector2i *center, building_t **stock, int **bg)
{
    int i = 0;
    int *select = malloc(sizeof(int) * 2);
    sfVector2i **list = NULL;

    select[0] = 1;
    for (; stock[select[0]]->building[i] != NULL; i++);
    select[1] = rand() % i;
    put_center_building(select, town, center, stock);

    put_center_background(select, bg, center, stock);
    list = get_center_building_path(stock, center, select);
    // for (int i = 0; list[i] != NULL; i++)
    //     free(list[i]);
    // free(list);
    free(select);
    return list;
}

void place_building
(building_t **stock, int **town, int **bg, sfVector2i **list)
{
    // int random = rand() % (15 - 10 + 1) + 10;
    int random = 1;
    int i = 0;

    for (; i < random; i++)
        random_building(stock, town, list);
}

void generate_town(void)
{
    int line = get_random_line();
    // int cols = rand() % (line - (line - 5) + 1) + (line - 5);
    line = 44;
    int cols = 80;
    building_t **stock = create_stock();
    int **town = create_int_array(cols, line, -1, -2);
    int **bg = get_background(town, -2, 192);
    sfVector2i *center = get_center_town(line, cols);
    sfVector2i **list = NULL;

    if (town == NULL || center == NULL)
        return;
    town[center->y][center->x] = 1;
    list = get_center_building(town, center, stock, bg);
    place_building(stock, town, bg, list);
    // print_map(town, line, cols);
    create_window_building(town, bg);
    free_town(center, town, stock);
    for (int i = 0; list[i] != NULL; i++)
        free(list[i]);
}
