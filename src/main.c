/*
** EPITECH PROJECT, 2022
** main.c
** File description:
** main
*/

#include "aldric.h"
#include "my.h"
#include "rpg.h"
#include <stdio.h>
#include <stdlib.h>

int main(int ac, char **av, char **env)
{
    (void)ac;
    (void)av;
    if (env[0] == NULL) {
        my_printf("can't run csfml without env\n");
        return 84;
    }
    float **map = procedural_create_map(10, 10);
    int *permutation = create_permutation_table(256);

    // for (int i = 0; permutation[i] != -2; i++)
    //     printf("%d ", permutation[i]);
    // printf("\n");

    for (int y = 0; map[y] != NULL; y++) {
        for (int x = 0; map[y][x] != -2; x++) {
            map[y][x] = ((perlin_noise((float)x * 0.01, (float)y * 0.01, permutation) * 100) + 1) / 2;
        }
    }
    for (int y = 0; map[y] != NULL; y++) {
        for (int x = 0; map[y][x] != (float)-2; x++)
            printf("%0.5f ", map[y][x]);
        printf("\n");
    }

    for (int i = 0; map[i] != NULL; i++)
        free(map[i]);
    free(map);
    free(permutation);
    // create_window();
    return 0;
}
