/*
** EPITECH PROJECT, 2022
** utils.c
** File description:
** utils
*/

#include <stdlib.h>
#include <stdint.h>
#include "map.h"
#include "my.h"

int **create_int_array(int x, int y, int content, int limit)
{
    int **array = malloc(sizeof(int *) * (y + 1));
    int i = 0;

    if (array == NULL)
        return NULL;
    array[y] = NULL;
    for (; i < y; i++) {
        array[i] = malloc(sizeof(int) * (x + 1));
        array[i][x] = limit;
    }
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; j++)
            array[i][j] = content;
    }
    return array;
}

void my_putarr_int(int **array, int limit)
{
    int j = 0;

    for (int i = 0; array[i] != NULL; i++) {
        for (j = 0; array[i][j + 1] != limit; j++)
            my_printf("%d ", array[i][j]);
        my_printf("%d\n", array[i][j]);
    }
}

int check_is_asset_file(char *file)
{
    if (my_strcmp(file, ".") == 0 || my_strcmp(file, "..") == 0)
        return 0;
    return 1;
}

void put_array_in_array(int **dest, int **src, sfVector2i pos, int limit)
{
    for (int i = 0; src[i] != NULL; i++) {
        for (int j = 0; src[i][j] != limit; j++)
            dest[i + pos.y][j + pos.x] = src[i][j];
    }
}

int random_tiles(int road, int diff)
{
    int random = rand() % 100;
    int random2 = 0;

    if (random < 61)
        return road;
    else {
        random2 = rand() % diff;
        return road + random2;
    }
}
