/*
** EPITECH PROJECT, 2022
** menu_bouttons.c
** File description:
** menu_bouttons
*/

#include "rpg.h"
#include <stdlib.h>
#include <stdio.h>

void lunch_game(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue) {
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue) {
            game->game_status = GAME;
        }
    }
}

button_t **initstartboutton(void)
{
    button_t **menu = malloc(sizeof(button_t*) * 3);
    menu[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){300, 300});
    menu[0]->action = lunch_game;
    menu[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){300, 420});
    menu[1]->action = lunch_game;
    //menu[2] = creat_button();
    return menu;
}
