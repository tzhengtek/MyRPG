/*
** EPITECH PROJECT, 2022
** map_perlin_noise.c
** File description:
** mapperlin_noise
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"
#include "perlinoise.h"

static void condition_create_random_map
(float **result, int i, int j, int **map)
{
    if (result[i][j] > INTERVAL_1 && result[i][j] < INTERVAL_2)
        map[i][j] = random_tiles(GRASS, DIFF_TILES_GRASS);
    else
        map[i][j] = random_tiles(DIRT, DIFF_TILES_ROAD);
}

static int **create_random_map(float **result)
{
    int **map = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, END_INT);

    for (int i = 0; result[i] != NULL; i++) {
        for (int j = 0; result[i][j] != END_INT; j++)
            condition_create_random_map(result, i, j, map);
    }
    free_array_float(result);
    return map;
}

static float **create_map_perlin_noise(int *permutation)
{
    float **result = create_array_float(SIZE_MAP_X, SIZE_MAP_Y, END_INT);
    float value_y = 0;
    float value_x = 0;
    float n = 0;

    for (int y = 0; y < SIZE_MAP_Y; y++) {
        for (int x = 0; x < SIZE_MAP_X; x++) {
            value_x = (float)(x * (1 / SCALE));
            value_y = (float)(y * (1 / SCALE));
            n = perlin_noise(value_x, value_y, permutation);
            n += 1.0;
            n /= 2;
            result[y][x] = n;
        }
    }
    return result;
}

int **get_map_perlin_noise(void)
{
    int *permutation = create_permutation_table(256);
    float **result = NULL;
    int **map = NULL;

    result = create_map_perlin_noise(permutation);
    map = create_random_map(result);
    free(permutation);
    return map;
}
