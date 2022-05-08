/*
** EPITECH PROJECT, 2022
** collide.c
** File description:
** collide
*/

#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include "rpg.h"

sfBool is_coll_point_circ(sfVector2f point, circle_t circle)
{
    float dist_x = point.x - circle.x;
    float dist_y = point.y - circle.y;
    float distance = sqrt((dist_x * dist_x) + (dist_y * dist_y));

    if (distance <= circle.radius) {
        return sfTrue;
    }
    return sfFalse;
}

static float clamp(float min, float max, float n)
{
    if (n < min)
        return min;
    if (n > max)
        return max;
    return n;
}

sfBool is_coll_rect_circ(sfIntRect rect, circle_t circle)
{
    float x = clamp(rect.left, rect.left + rect.width, circle.x);
    float y = clamp(rect.top, rect.top + rect.height, circle.y);
    float dist = sqrtf(powf(x - circle.x, 2) + powf(y - circle.y, 2));

    if (dist < circle.radius)
        return sfTrue;
    else
        return sfFalse;
}

sfBool collide_rects
(sfVector2f pos1, sfIntRect rect1, sfVector2f pos2, sfIntRect rect2)
{
    if (pos1.x < pos2.x + rect2.width && pos1.x + rect1.width > pos2.x &&
        pos1.y < pos2.y + rect2.height && pos1.y + rect1.height > pos2.y)
        return sfTrue;
    else
        return sfFalse;
}
