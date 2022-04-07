/*
** EPITECH PROJECT, 2022
** RPG_folder
** File description:
** option_boutton
*/

#include "rpg.h"
#include <stdio.h>
#include <stdlib.h>

void follow_mouse(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue) {
        boutton->pos.y = mouse_pos.y;
        boutton->pos.x = mouse_pos.x;
    }
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}

void slider(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue)
        boutton->pos.x = mouse_pos.x;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}

button_t **initsettingsboutton(void)
{
    button_t **settings = malloc(sizeof(button_t*) * 3);
    settings[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 300});
    settings[0]->action = follow_mouse;
    settings[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){400, 50});
    settings[1]->action = slider;
    return settings;
}
