/*
** EPITECH PROJECT, 2022
** gameobject.c
** File description:
** gameobject
*/

#include "rpg.h"
#include <stdlib.h>

gameobject_t *create_gameobject(void)
{
    gameobject_t *obj = malloc(sizeof(gameobject_t));

    if (obj == NULL)
        return NULL;
    obj->pos.x = 0;
    obj->pos.y = 0;
    obj->vel.x = 0;
    obj->vel.y = 0;
    obj->rect = sfRectangleShape_create();
    return obj;
}

void free_gameobject(gameobject_t *obj)
{
    sfRectangleShape_destroy(obj->rect);
    free(obj);
}
