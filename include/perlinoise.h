/*
** EPITECH PROJECT, 2022
** perlinoise.h
** File description:
** perlinoise
*/

#ifndef PERLINOISE_H_
    #define PERLINOISE_H_

    #include <SFML/Graphics.h>

int **create_int_array(int x, int y, int content, int limit);
int *create_permutation_table(int size);
sfVector2f create_vector_float(float x, float y);
float lerp(float step, float a, float b);
float fade(float x);
float dot_product(sfVector2f vec1, sfVector2f vec2);
sfVector2f choose_vector(int value);
float **create_array_float(int x, int y, int limit);
void free_array_float(float **array);
float perlin_noise(float x, float y, int *permutation);

#endif /* !PERLINOISE_H_ */
