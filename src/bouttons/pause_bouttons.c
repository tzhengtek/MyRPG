/*
** EPITECH PROJECT, 2022
** pause
** File description:
** pause_bouttons
*/

#include "rpg.h"
#include <stdio.h>
#include <stdlib.h>

void back_menu(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue) {
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue) {
            boutton->is_on = sfTrue;
        } else if (boutton->is_on == sfTrue) {
            boutton->is_on = sfFalse;
            game->game_status = START;
        } else
            boutton->is_on = sfFalse;
    } else
        boutton->is_on = sfFalse;
}

button_t **initpauseboutton(void)
{
    button_t **pause = malloc(sizeof(button_t*) * 4);
    pause[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 300});
    pause[0]->action = quite_game;
    pause[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){400, 50});
    pause[1]->action = option_game;
    pause[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){520, 200});
    pause[2]->action = back_menu;
    pause[3] = NULL;
    return pause;
}
