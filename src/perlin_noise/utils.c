/*
** EPITECH PROJECT, 2022
** utils.c
** File description:
** utils
*/

#include <stdlib.h>

float **create_array_float(int x, int y, int limit)
{
    float **array = malloc(sizeof(float *) * (y + 1));

    array[y] = NULL;
    for (int i = 0; i < y; i++) {
        array[i] = malloc(sizeof(float) * (x + 1));
        array[i][x] = limit;
    }
    return array;
}

void free_array_float(float **array)
{
    for (int i = 0; array[i] != NULL; i++)
        free(array[i]);
    free(array);
}
