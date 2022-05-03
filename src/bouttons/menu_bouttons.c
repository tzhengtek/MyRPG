/*
** EPITECH PROJECT, 2022
** menu_bouttons.c
** File description:
** menu_bouttons
*/

#include "rpg.h"
#include <stdlib.h>
#include <stdio.h>
#include "boutons_macro.h"

void quite_game(button_t *boutton, sfRenderWindow *window,
game_t *game)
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
game_t *game)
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
game_t *game)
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
    button_t **menu = malloc(sizeof(button_t*) * (NBR_BT_MENU + 1));

    menu[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){BT_QUIT_LEFT, BT_QUIT_TOP, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_MENU_QUIT, POS_Y_MENU_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    menu[0]->action = quite_game;
    menu[0]->update = change_state;
    menu[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){BT_PLAY_LEFT, BT_PLAY_TOP, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_MENU_PLAY, POS_Y_MENU_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    menu[1]->action = lunch_game;
    menu[1]->update = change_state;
    menu[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){BT_OPTION_LEFT, BT_OPTION_TOP, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_MENU_OPTION, POS_Y_MENU_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    menu[2]->action = option_game;
    menu[2]->update = change_state;
    menu[3] = NULL;
    return menu;
}
