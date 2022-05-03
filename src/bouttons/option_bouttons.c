/*
** EPITECH PROJECT, 2022
** RPG_folder
** File description:
** option_boutton
*/

#include "rpg.h"
#include <stdio.h>
#include <stdlib.h>
#include "boutons_macro.h"

void follow_mouse(button_t *boutton, sfRenderWindow *window,
game_t *game)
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

void slider_music_volume(button_t *boutton, sfRenderWindow *window,
game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue) {
        boutton->pos.x = mouse_pos.x;
    }
    if (boutton->pos.x < 150)
        boutton->pos.x = 150;
    if (boutton->pos.x > 350)
        boutton->pos.x = 350;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    game->music_volume = ((boutton->pos.x - 150) * 100 / (350 - 150));
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}

void initsettingsboutton_player_input(button_t **settings)
{
    settings[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_DOWN},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[2]->action = change_down_input;
    settings[2]->update = change_state;
    settings[3] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_LEFT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[3]->action = change_left_input;
    settings[3]->update = change_state;
    settings[4] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_RIGHT},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[4]->action =  change_rigth_input;
    settings[4]->update = change_state;
    settings[5] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_ATTACK},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[5]->action = change_attak_input;
    settings[5]->update = change_state;
    settings[6] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_DASH},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[6]->action = change_dash_input;
    settings[6]->update = change_state;
    settings[9] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_COMP},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[9]->action = change_comp_input;
    settings[9]->update = change_state;
}

button_t **initsettingsboutton(void)
{
    button_t **settings = malloc(sizeof(button_t*) * (NBR_BT_OPTION + 1));

    settings[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_SLIDER, POS_Y_OPTION_SLIDER},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[0]->action = slider_music_volume;
    settings[0]->update = change_state;
    settings[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_UP},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[1]->action = change_up_input;
    settings[1]->update = change_state;
    initsettingsboutton_player_input(settings);
    settings[7] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_BACK_MENU, POS_Y_OPTION_MENU},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[7]->action = back_menu;
    settings[7]->update = change_state;
    settings[8] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, BIG_BT_WIDTH, BIG_BT_HEIGHT},
    (sfVector2f){POS_X_KEYSET, POS_Y_OPTION_INV},
    sfTexture_createFromFile(SPRITE_SHEET, NULL));
    settings[8]->action = change_inv_input;
    settings[8]->update = change_state;
    settings[10] = NULL;
    return settings;
}
