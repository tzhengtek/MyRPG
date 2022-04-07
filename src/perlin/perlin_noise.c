/*
** EPITECH PROJECT, 2022
** perlin_noise.c
** File description:
** perlin_noise
*/

#include "aldric.h"
#include "math.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static float fade(float x)
{
    return powf(x, 3) * (x * (x * 6 - 15) + 10);
}

static float lerp(float a, float b, float step)
{
    return a + step * (b - a);
}

static int *random_permutation(int *permutation, int size)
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

sfVector2f create_vector(float x, float y)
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
        return create_vector(1.0, 1.0);
    if (h == 1)
        return create_vector(-1.0, 1.0);
    if (h == 2)
        return create_vector(-1.0, -1.0);
    return create_vector(1.0, -1.0);
}

int dot_product(sfVector2f vec1, sfVector2f vec2)
{
    return vec1.x * vec2.x + vec1.y * vec2.y;
}

float get_vector_length(float x, float y)
{
    return sqrt((x * x) + (y * y));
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

    sfVector2f topRight = create_vector(xf - 1.0, yf);
    sfVector2f topLeft = create_vector(xf, yf);
    sfVector2f bottomRight = create_vector(xf - 1.0, yf - 1.0);
    sfVector2f bottomLeft = create_vector(xf, yf - 1.0);

    int valueTopRight = permutation[permutation[x_floor + 1] + y_floor];
    int valueTopLeft = permutation[permutation[x_floor] + y_floor];
    int valueBottomRight = permutation[permutation[x_floor + 1] + y_floor + 1];
    int valueBottomLeft = permutation[permutation[x_floor] + y_floor + 1];

    // sfVector2f VecdotBottomRight = sfVector2f VecdotBottomLeft = // sfVector2f VecdotTopLeft =

    int dotTopRight = dot_product(topRight, choose_vector(valueTopRight));
    int dotTopLeft = dot_product(topLeft, choose_vector(valueTopLeft));
    int dotBottomLeft = dot_product(bottomLeft, choose_vector(valueBottomLeft));
    int dotBottomRight = dot_product(bottomRight, choose_vector(valueBottomRight));

    float u = fade(xf);
    float v = fade(yf);

    return lerp(u, lerp(v, dotBottomLeft, dotTopLeft), lerp(v, dotBottomRight, dotTopRight));
}
