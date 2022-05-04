/*
** EPITECH PROJECT, 2022
** inventory_map
** File description:
** menu_inv
*/


#include "rpg.h"
#include <stdio.h>

void go_inv(game_t *game)
{
    int i = 0;
    int id = 0;
    for (int j = 0; game->inputs[j].action != null; j++) {
        if (game->inputs[j].action == keyinv
        && game->inputs[j].pressed == sfTrue) {
            i = 1;
            id = j;
        }
    }
    if (game->game_status == GAME && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = INV;
        game->inputs[id].is_done = sfTrue;
        return;
    }
    if (game->game_status == INV && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = GAME;
        game->inputs[id].is_done = sfTrue;
    }
}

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

void inv_menu(sfRenderWindow *window, game_t *game, sfEvent event)
{
    sfRenderWindow_clear(window, sfBlack);
    // for (int i = 0; game->bouttons.setingsbouton[i] != NULL; i++)
    //     sfRenderWindow_drawRectangleShape(window,
    //     game->bouttons.setingsbouton[i]->rect, NULL);
    // for (int i = 0; game->bouttons.setingsbouton[i] != NULL; i++)
    //     game->bouttons.setingsbouton[i]->action(game->bouttons.setingsbouton[i],
    //     window, event, game);
    // printf("%.2f\n", game->music_volume);
    printf("in_inv\n");
    update_delta_time(game);
    go_inv(game);
    sfRenderWindow_display(window);
}
