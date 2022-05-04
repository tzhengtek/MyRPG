/*
** EPITECH PROJECT, 2022
** can_see_point.c
** File description:
** can_see_point
*/

#include <math.h>
#include <stdbool.h>
#include "rpg.h"

bool is_wall(game_t *game, sfVector2f pos)
{
    return false;
}

float dist_between_points(sfVector2f pos1, sfVector2f pos2)
{
    float dist = 0.0;
    sfVector2f a = {0, 0};

    a.x = abs(pos1.x - pos2.x);
    a.y = abs(pos1.y - pos2.y);
    dist = sqrtf(powf(a.x, 2) + powf(a.y, 2));
    return dist;
}

bool can_see_point(sfVector2f start, sfVector2f end, game_t *game)
{
    sfVector2f inter = {0, 0};
    float dist = 0.0;
    float angle = 0.0;
    sfVector2f a = {0, 0};
    sfVector2f offset = {0, 0};

    if (start.y < end.y) {
        inter.y = roundf(start.y / TILE) * TILE - 1;
        offset.y = -TILE;
    } else {
        inter.y = roundf(start.y / TILE) * TILE + TILE;
        offset.y = TILE;
    }
    dist = dist_between_points(start, end);
    angle = cosf(a.x / dist);
    inter.x = start.x + (start.y - inter.y) / tanf(angle);
    offset.x = TILE / tanf(angle);

    if (is_wall(game, inter) == true)
        return false;

    while (dist_between_points(inter, start) < dist) {
        inter.x += offset.x;
        inter.y += offset.y;
        if (is_wall(game, inter) == true)
            return false;
    }
    return true;
}
