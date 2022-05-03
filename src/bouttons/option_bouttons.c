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
    settings[3] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){900, 175});
    settings[3]->action = change_down_input;
    settings[4] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){900, 250});
    settings[4]->action = change_left_input;
    settings[5] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){900, 325});
    settings[5]->action =  change_rigth_input;
    settings[6] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){900, 400});
    settings[6]->action = change_attak_input;
    settings[7] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){900, 475});
    settings[7]->action = change_dash_input;
    settings[10] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){150, 650});
    settings[10]->action = change_comp_input;
}

button_t **initsettingsboutton(void)
{
    button_t **settings = malloc(sizeof(button_t*) * 12);
    settings[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 300});
    settings[0]->action = follow_mouse;
    settings[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 50});
    settings[1]->action = slider_music_volume;
    settings[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){900, 100});
    settings[2]->action = change_up_input;
    initsettingsboutton_player_input(settings);
    settings[8] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){200, 650});
    settings[8]->action = back_menu;
    settings[9] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){100, 650});
    settings[9]->action = change_inv_input;
    settings[11] = NULL;
    return settings;
}
