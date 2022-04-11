/*
** EPITECH PROJECT, 2022
** generate_town.c
** File description:
** generate_town
*/

#include <stdint.h>
#include <stdlib.h>
#include "map.h"
#include "my.h"

int **create_int_array(int x, int y, int end)
{
    int **array = malloc(sizeof(int *) * (y + 1));
    int i = 0;

    array[y] = NULL;
    for (; i < y; i++) {
        array[i] = malloc(sizeof(int) * (x + 1));
        array[i][x] = end;
    }
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; j++)
            array[i][j] = 0;
    }
    return array;
}

vector_t get_rand_center(int line, int cols)
{
    vector_t pos;
    vector_t *center = NULL;
    center = malloc(sizeof(vector_t) * 4);

    center[0].y = line / 2 - 1;
    center[0].x = cols / 2 - 1;
    center[1].y = line / 2 - 1;
    center[1].x = cols / 2;
    center[2].y = line / 2;
    center[2].x = cols / 2 - 1;
    center[3].y = line / 2;
    center[3].x = cols / 2;
    int random = rand() % 4;
    pos.x = center[random].x;
    pos.y = center[random].y;
    return pos;
}

vector_t get_center(int line, int cols)
{
    vector_t pos;

    if (line % 2 != 0) {
        pos.x = line / 2 + 1;
        pos.y = line / 2 + 1;
    }
    if (line % 2 == 0)
        pos = get_rand_center(line, cols);
    return pos;
}
int start_map(void)
{
    char *value = malloc(sizeof(char));
    int line = 10;
    int cols = 10;
    int end = -2;
    int **map = create_int_array(line, cols, end);
    vector_t pos;

    srand((intptr_t)&value);
    pos = get_center(line, cols);
    for (int i = 0; map[i] != NULL; i++) {
        for (int j = 0; map[i][j] != end; j++)
            my_printf("%d ", map[i][j]);
        my_printf("\n");
    }
    my_printf("%d   %d\n", pos.y, pos.x);
    free(value);
}