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
#include "perlinoise.h"
#include "macro_layer.h"
#include "map.h"

static sfVector2f *create_list_vector(float xf, float yf)
{
    sfVector2f *vector = malloc(sizeof(sfVector2f) * 4);

    vector[0] = create_vector_float(xf - 1.0, yf - 1.0);
    vector[1] = create_vector_float(xf, yf - 1.0);
    vector[2] = create_vector_float(xf - 1.0, yf);
    vector[3] = create_vector_float(xf, yf);

    return vector;
}

static float *create_list_value(int *permutation, int x_floor, int y_floor)
{
    float *value = malloc(sizeof(float) * 4);

    value[0] = permutation[permutation[x_floor + 1] + y_floor + 1];
    value[1] = permutation[permutation[x_floor] + y_floor + 1];
    value[2] = permutation[permutation[x_floor + 1] + y_floor];
    value[3] = permutation[permutation[x_floor] + y_floor];

    return value;
}

static float *create_list_dot(float *list_value, sfVector2f *list_vector)
{
    float *dot = malloc(sizeof(float) * 4);

    dot[0] = dot_product(list_vector[0], choose_vector(list_value[0]));
    dot[1] = dot_product(list_vector[1], choose_vector(list_value[1]));
    dot[2] = dot_product(list_vector[2], choose_vector(list_value[2]));
    dot[3] = dot_product(list_vector[3], choose_vector(list_value[3]));

    return dot;
}

static void free_all_list(float *list_value, float *list_dot, sfVector2f *list_vector)
{
    free(list_dot);
    free(list_value);
    free(list_vector);
}

float perlin_noise(float x, float y, int *permutation)
{
    int x_floor = (int)floor(x) % 256;
    int y_floor = (int)floor(y) % 256;
    float xf = x - floorf(x);
    float yf = y - floorf(y);
    sfVector2f *list_vector = create_list_vector(xf ,yf);
    float *list_value = create_list_value(permutation, x_floor, y_floor);
    float *list_dot = create_list_dot(list_value, list_vector);
    float u = fade(xf);
    float v = fade(yf);
    float result_lerp_left = lerp(v, list_dot[2], list_dot[1]);
    float result_lerp_right = lerp(v, list_dot[3], list_dot[0]);
    float result_lerp = lerp(u, result_lerp_left, result_lerp_right);

    free_all_list(list_value, list_dot, list_vector);
    return result_lerp;
}
