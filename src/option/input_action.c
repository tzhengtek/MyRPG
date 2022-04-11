/*
** EPITECH PROJECT, 2022
** input_chnage
** File description:
** input_action
*/

#include "rpg.h"
#include <stdio.h>

void change_up_input(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue)
        change_input(window, game, &game->inputs[get_action_id(game->inputs, up)]);
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}

void change_down_input(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue)
        change_input(window, game, &game->inputs[get_action_id(game->inputs, down)]);
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}

void change_left_input(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue)
        change_input(window, game, &game->inputs[get_action_id(game->inputs, left)]);
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}

void change_rigth_input(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue)
        change_input(window, game, &game->inputs[get_action_id(game->inputs, right)]);
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}
void change_attak_input(button_t *boutton, sfRenderWindow *window,
sfEvent event, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            boutton->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && boutton->is_on == sfTrue)
        change_input(window, game, &game->inputs[get_action_id(game->inputs, attack)]);
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    boutton->is_on == sfTrue)
        boutton->is_on = sfFalse;
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
}
