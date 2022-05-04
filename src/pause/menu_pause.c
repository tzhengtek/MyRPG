/*
** EPITECH PROJECT, 2022
** pause
** File description:
** menu_pause
*/

#include "rpg.h"
#include <stdio.h>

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

void go_pause(game_t *game)
{
    int i = 0;
    int id = 0;

    for (int j = 0; game->inputs[j].action != null; j++) {
        if (game->inputs[j].action == keypause
        && game->inputs[j].pressed == sfTrue) {
            i = 1;
            id = j;
        }
    }
    if (game->game_status == GAME && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = PAUSE;
        game->inputs[id].is_done = sfTrue;
        return;
    }
    if (game->game_status == PAUSE && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = GAME;
        game->inputs[id].is_done = sfTrue;
    }
}

void pause_menu(sfRenderWindow *window, game_t *game)
{
    sfRenderWindow_clear(window, sfBlack);
    for (int i = 0; game->bouttons.pausebouton[i] != NULL; i++) {
        sfRenderWindow_drawRectangleShape(window,
        game->bouttons.pausebouton[i]->rect, NULL);
        game->bouttons.pausebouton[i]->action(game->bouttons.pausebouton[i],
        window, game);
        game->bouttons.pausebouton[i]->update(game->bouttons.pausebouton[i],
        window);
    }
    update_delta_time(game);
    go_pause(game);
    sfRenderWindow_display(window);
}
