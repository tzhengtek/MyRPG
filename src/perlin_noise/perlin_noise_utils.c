/*
** EPITECH PROJECT, 2022
** perlin_noise_utils.c
** File description:
** perlin_noise_utils
*/

#include <SFML/Graphics.h>
#include <math.h>

float fade(float x)
{
    return powf(x, 3) * (x * (x * 6 - 15) + 10);
}

float lerp(float step, float a, float b)
{
    return a + step * (b - a);
}

sfVector2f create_vector_float(float x, float y)
{
    sfVector2f point;

    point.x = x;
    point.y = y;
    return point;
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
