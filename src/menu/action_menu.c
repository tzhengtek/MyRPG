/*
** EPITECH PROJECT, 2022
** action_menu.c
** File description:
** action_menu
*/

#include "rpg.h"

void quite_game(button_t *boutton, sfRenderWindow *window,
game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window, game);

    game = game;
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
    sfVector2f mouse_pos = mouse_position(window, game);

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
    sfVector2f mouse_pos = mouse_position(window, game);

    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue) {
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue) {
            update_pos_boutons(game->bouttons.setingsbouton, game);
            game->game_status = OPTION;
        }
    }
}
