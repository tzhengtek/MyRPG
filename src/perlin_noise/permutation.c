/*
** EPITECH PROJECT, 2022
** permutation.c
** File description:
** permutation
*/

#include <stdlib.h>
#include "macro_layer.h"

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

int *create_permutation_table(int size)
{
    int *permutation = malloc(sizeof(int) * (2 * size + 1));

    if (permutation == NULL)
        return NULL;
    permutation[2 * size] = END_INT;
    for (int i = 0; i < size; i++)
        permutation[i] = i;
    random_permutation(permutation, size);
    for (int i = 0; i < size; i++)
        permutation[i + size] = permutation[i];
    return permutation;
}
