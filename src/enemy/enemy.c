/*
** EPITECH PROJECT, 2022
** enemy.c
** File description:
** enemy
*/

#include "aldric.h"
#include <stdlib.h>

enemy_t *create_enemy(void)
{
    enemy_t *enemy = malloc(sizeof(enemy_t));

    if (enemy == NULL)
        return NULL;
    enemy->obj = create_gameobject();
    sfRectangleShape_setPosition(enemy->obj->rect, enemy->obj->pos);
    sfRectangleShape_setSize(enemy->obj->rect, (sfVector2f) { 40, 40 });
    sfRectangleShape_setFillColor(enemy->obj->rect, sfRed);
    return enemy;
}

void free_enemy(enemy_t *enemy)
{
    free_gameobject(enemy->obj);
    free(enemy);
}
