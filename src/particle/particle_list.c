/*
** EPITECH PROJECT, 2022
** particle_list.c
** File description:
** particle_list
*/

#include <stdlib.h>
#include "rpg.h"

particle_t **particle_list_append(particle_t **list, particle_t *append)
{
    int len = 0;
    particle_t **new;

    while (list[len] != NULL)
        len++;
    new = malloc(sizeof(particle_t) * (len + 1));
    for (int i = 0; list[i] != NULL; i++) {
        new[i] = list[i];
        new[i + 1] = NULL;
    }
    new[len] = append;
    new[len + 1] = NULL;
    free(list);
    return new;
}

void particle_list_pop(particle_t **list, int id)
{
    particle_t *tmp = list[id];

    for (int i = id; list[i] != NULL; i++) {
        list[i] = list[i + 1];
    }
    free_particle(tmp);
}
