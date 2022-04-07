/*
** EPITECH PROJECT, 2022
** tools.c
** File description:
** sf_tools
*/

#include "rpg.h"

sfBool is_in_square(sfVector2f pos, sfFloatRect rect)
{
    if (pos.x > rect.left && pos.x < rect.left + rect.width)
        if (pos.y > rect.top && pos.y < rect.top + rect.height)
            return sfTrue;
    return sfFalse;
}

sfVector2f mouse_position(sfRenderWindow *window)
{
    sfVector2u size = sfRenderWindow_getSize(window);
    sfVector2f click_position;
    click_position.x = sfMouse_getPositionRenderWindow(window).x;
    click_position.y = sfMouse_getPositionRenderWindow(window).y;
    return click_position;
}
