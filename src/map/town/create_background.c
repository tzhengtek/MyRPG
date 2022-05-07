/*
** EPITECH PROJECT, 2022
** create_background.c
** File description:
** craete_background
*/

#include <stdlib.h>
#include <SFML/System/Export.h>
#include "map.h"
#include "macro_layer.h"

int **get_background(int **src, int limit, int id_sprite)
{
    int j = 0;
    int index_end = nb_line_int(src);
    int **dest = malloc(sizeof(int *) * (index_end + 1));

    if (dest == NULL)
        return NULL;
    dest[index_end] = NULL;
    for (int i = 0; src[i] != NULL; i++)
        dest[i] = malloc(sizeof(int) * (my_intlen(src[i], limit) + 1));
    for (int i = 0; src[i] != NULL; i++) {
        for (j = 0; src[i][j] != limit; j++)
            dest[i][j] = id_sprite;
        dest[i][j] = limit;
    }
    return dest;
}

void put_center_background
(int *select, int **bg, sfVector2i *pos, building_t **stock)
{
    int size_x = stock[select[0]]->size[select[1]].x;
    int size_y = stock[select[0]]->size[select[1]].y;
    sfVector2i position = {pos->x - (size_x / 2), pos->y - (size_y / 2)};

    for (int i = position.y - 2; i < position.y + size_y + 2; i++) {
        for (int j = position.x - 2; j < position.x + size_x + 2; j++) {
            if (i == position.y - 2 || i == position.y + size_y + 1)
                bg[i][j] = DIRT;
            if (j == position.x - 2 || j == position.x + size_x + 1)
                bg[i][j] = DIRT;
        }
    }
}

void put_building_background
(int **bg, int **building, sfVector2i pos, int limit)
{
    int size_x = nb_line_int(building);
    int size_y = my_intlen(building[0], limit);

    for (int i = pos.y; i < pos.y + size_x; i++) {
        for (int j = pos.x; j < pos.x + size_y; j++)
            bg[i][j] = DIRT;
    }
}
