/*
** EPITECH PROJECT, 2022
** utils3.c
** File description:
** utils3
*/

#include <stdlib.h>

int count_obj(int *map, int count)
{
    for (int j = 0; map[j] != -2; j++) {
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
