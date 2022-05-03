/*
** EPITECH PROJECT, 2022
** utils3.c
** File description:
** utils3
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

int count_obj(int *map, int count)
{
    for (int j = 0; map[j] != END_INT; j++) {
        if (map[j] != -1)
            count++;
    }
    return count;
}

int count_nb_object(int **map)
{
    int count = 0;

    for (int i = 0; map[i] != NULL; i++)
        count = count_obj(map[i], count);
    return count;
}

void window_event(sfRenderWindow *window, sfEvent *event)
{
    while (sfRenderWindow_pollEvent(window, event)) {
        if (event->key.code == sfKeyEscape)
            sfRenderWindow_close(window);
    }
}
