/*
** EPITECH PROJECT, 2022
** pnj.c
** File description:
** pnj
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

pnj_t create_pnj(game_map_t *game_map, sfIntRect rect, sfVector2f pos, int nb)
{
    pnj_t pnj;

    pnj.obj = create_gameobject();
    sfRectangleShape_setTexture(pnj.obj->rect, game_map->sp, 0);
    sfRectangleShape_setTextureRect(pnj.obj->rect, rect);
    sfRectangleShape_setPosition(pnj.obj->rect, pos);
    sfRectangleShape_setSize(pnj.obj->rect, (sfVector2f){P_SIZE, P_SIZE});
    pnj.range = (circle_t) {pos.x + SIZE_SP, pos.y + SIZE_SP, RANGE};
    pnj.state = nb;
    return pnj;
}

pnj_t *create_all_pnj(int size, game_map_t *game_map)
{
    pnj_t *pnj = malloc(sizeof(pnj_t) * size);
    sfVector2f pos = {1000, 1000};

    for (int i = 0; i < size; i++)
        pnj[i] = create_pnj(game_map, PNJ1, (sfVector2f)
        {pos.x + (i * 700), pos.y}, i);
    return pnj;
}
