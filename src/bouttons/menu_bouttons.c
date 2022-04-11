/*
** EPITECH PROJECT, 2022
** menu_bouttons.c
** File description:
** menu_bouttons
*/

#include "rpg.h"
#include <stdlib.h>
#include <stdio.h>

void quite_game(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue) {
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue) {
            sfRenderWindow_close(window);
        }
    }
}

void lunch_game(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue) {
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue) {
            boutton->is_on = sfTrue;
        } else if (boutton->is_on == sfTrue) {
            boutton->is_on = sfFalse;
            game->game_status = GAME;
        } else
            boutton->is_on = sfFalse;
    } else
        boutton->is_on = sfFalse;
}

void option_game(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue) {
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue) {
            game->game_status = OPTION;
        }
    }
}

button_t **initstartboutton(void)
{
    button_t **menu = malloc(sizeof(button_t*) * 4);
    menu[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 300});
    menu[0]->action = quite_game;
    menu[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){500, 300});
    menu[1]->action = lunch_game;
    menu[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){750, 300});
    menu[2]->action = option_game;
    menu[3] = NULL;
    return menu;
}
