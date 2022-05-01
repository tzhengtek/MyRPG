/*
** EPITECH PROJECT, 2022
** get_center_town.c
** File description:
** get_center_town
*/

#include <SFML/System/Export.h>
#include <stdlib.h>
#include "map.h"
#include "my.h"

static int get_center_pos(int size)
{
    int random = rand() % 2;

    if (size % 2 == 1)
        return size / 2;
    else
        return (size / 2) - random;
}

static sfVector2i *get_center(int line, int cols)
{
    sfVector2i *pos = malloc(sizeof(sfVector2i));

    pos->y = get_center_pos(line);
    pos->x = get_center_pos(cols);
    return pos;
}

sfVector2i *get_center_town(int line, int cols)
{
    sfVector2i *pos = NULL;

    pos = get_center(line, cols);
    return pos;
}
