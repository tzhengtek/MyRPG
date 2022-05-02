/*
** EPITECH PROJECT, 2022
** perlin_noise.c
** File description:
** perlin_noise
*/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SFML/Graphics.h>
#include "macro_layer.h"
#include "map.h"

static float fade(float x)
{
    return powf(x, 3) * (x * (x * 6 - 15) + 10);
}

static float lerp(float step, float a, float b)
{
    return a + step * (b - a);
}

static void random_permutation(int *permutation, int size)
{
    int pos1 = 0;
    int pos2 = 0;
    int tmp = 0;

    for (int i = 0; i < size * 2; i++) {
        pos1 = rand() % size;
        pos2 = rand() % size;
        tmp = permutation[pos1];
        permutation[pos1] = permutation[pos2];
        permutation[pos2] = tmp;
    }
}

sfVector2f create_vector_float(float x, float y)
{
    sfVector2f point;

    point.x = x;
    point.y = y;
    return point;
}

int *create_permutation_table(int size)
{
    char *seed = malloc(sizeof(char));
    int *permutation = malloc(sizeof(int) * (2 * size + 1));

    if (seed == NULL)
        return NULL;
    if (permutation == NULL)
        return NULL;
    srand((uintptr_t)seed);
    permutation[2 * size] = -2;
    for (int i = 0; i < size; i++)
        permutation[i] = i;
    random_permutation(permutation, size);
    for (int i = 0; i < size; i++)
        permutation[i + size] = permutation[i];
    free(seed);
    return permutation;
}

sfVector2f choose_vector(int value)
{
    int h = value % 4;

    if (h == 0)
        return create_vector_float(1.0, 1.0);
    if (h == 1)
        return create_vector_float(-1.0, 1.0);
    if (h == 2)
        return create_vector_float(-1.0, -1.0);
    return create_vector_float(1.0, -1.0);
}

float dot_product(sfVector2f vec1, sfVector2f vec2)
{
    return vec1.x * vec2.x + vec1.y * vec2.y;
}

float **procedural_create_map(int size_x, int size_y)
{
    int x = 0;
    float **map = malloc(sizeof(float *) * (size_y + 1));

    if (map == NULL)
        return NULL;
    map[size_y] = NULL;
    for (int x = 0; x < size_x; x++)
        map[x] = malloc(sizeof(float) * (size_x + 1));
    for (int y = 0; y < size_y; y++) {
        for (x = 0; x < size_x; x++)
            map[y][x] = (float)0;
        map[y][x] = (float)-2;
    }
    return map;
}

float perlin_noise(float x, float y, int *permutation)
{
    int x_floor = (int)floor(x) % 256;
    int y_floor = (int)floor(y) % 256;

    float xf = x - floorf(x);
    float yf = y - floorf(y);

    sfVector2f topRight = create_vector_float(xf - 1.0, yf - 1.0);
    sfVector2f topLeft = create_vector_float(xf, yf - 1.0);
    sfVector2f bottomRight = create_vector_float(xf - 1.0, yf);
    sfVector2f bottomLeft = create_vector_float(xf, yf);

    float valueTopRight = permutation[permutation[x_floor + 1] + y_floor + 1];
    float valueTopLeft = permutation[permutation[x_floor] + y_floor + 1];
    float valueBottomRight = permutation[permutation[x_floor + 1] + y_floor];
    float valueBottomLeft = permutation[permutation[x_floor] + y_floor];

    float dotTopRight = dot_product(topRight, choose_vector(valueTopRight));
    float dotTopLeft = dot_product(topLeft, choose_vector(valueTopLeft));
    float dotBottomLeft = dot_product(bottomLeft, choose_vector(valueBottomLeft));
    float dotBottomRight = dot_product(bottomRight, choose_vector(valueBottomRight));

    float u = fade(xf);
    float v = fade(yf);

    return lerp(u, lerp(v, dotBottomLeft, dotTopLeft), lerp(v, dotBottomRight, dotTopRight));
}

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

int **perlinnoise(void)
{
    int *permutation = create_permutation_table(256);
    float n = 0;
    float scale = 20;
    float **result = create_array_float(SIZE_MAP_X, SIZE_MAP_Y, -2);
    int **map = create_int_array(SIZE_MAP_X, SIZE_MAP_Y, -1, -2);

    for (int y = 0; y < SIZE_MAP_Y; y++) {
        for (int x = 0; x < SIZE_MAP_X; x++) {
            n = perlin_noise((float)(x * (1 / scale)), (float)(y * (1 / scale)), permutation);
            n += 1.0;
            n /= 2;
            result[y][x] = n;
        }
    }
    for (int i = 0; result[i] != NULL; i++) {
        for (int j = 0; result[i][j] != -2; j++) {
            if (result[i][j] > 0.3 && result[i][j] < 0.7)
                map[i][j] = GRASS;
            else
                map[i][j] = DIRT;
        }
    }
    free_array_float(result);
    return map;
}
