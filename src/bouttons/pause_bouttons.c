/*
** EPITECH PROJECT, 2022
** pause
** File description:
** pause_bouttons
*/

#include "rpg.h"
#include <stdio.h>
#include <stdlib.h>
#include "boutons_macro.h"

void back_menu(button_t *boutton, sfRenderWindow *window,
game_t *game)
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
    button_t **pause = malloc(sizeof(button_t*) * (NBR_BT_PAUSE + 1));

    pause[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){BT_QUIT_LEFT, BT_QUIT_TOP, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_PAUSE_QUIT, POS_Y_PAUSE_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    pause[0]->action = quite_game;
    pause[0]->update = change_state;
    pause[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){BT_OPTION_LEFT, BT_OPTION_TOP, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_PAUSE_OPTION, POS_Y_PAUSE_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    pause[1]->action = option_game;
    pause[1]->update = change_state;
    pause[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_PAUSE_MENU, POS_Y_PAUSE_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    pause[2]->action = back_menu;
    pause[2]->update = change_state;
    pause[3] = creat_button(sfRectangleShape_create(),
    (sfIntRect){BT_RESUM_LEFT, BT_RESUM_TOP, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_PAUSE_RESUM, POS_Y_PAUSE_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    pause[3]->action = lunch_game;
    pause[3]->update = change_state;
    pause[4] = NULL;
    return pause;
}
