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

void inits_lunch_quit(button_t **menu)
{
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
}

button_t **initstartboutton(void)
{
    button_t **menu = malloc(sizeof(button_t*) * (NBR_BT_MENU + 1));

    inits_lunch_quit(menu);
    menu[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){BT_OPTION_LEFT, BT_OPTION_TOP, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_MENU_OPTION, POS_Y_MENU_BT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    menu[2]->action = option_game;
    menu[2]->update = change_state;
    menu[3] = NULL;
    return menu;
}
