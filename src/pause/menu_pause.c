/*
** EPITECH PROJECT, 2022
** pause
** File description:
** menu_pause
*/

#include "rpg.h"
#include <stdio.h>

void update_pos_boutons(button_t **to_update, game_t *game)
{
    sfVector2f view = (sfVector2f){sfView_getCenter(game->view).x - WIDTH / 2,
    sfView_getCenter(game->view).y - HEIGHT / 2};
    sfVector2f pos;

    for (int i = 0; to_update[i] != NULL; i++) {
        pos.x = to_update[i]->pos.x + view.x;
        pos.y = to_update[i]->pos.y + view.y;
        sfRectangleShape_setPosition(to_update[i]->rect, pos);
    }
}

void back_menu(button_t *boutton, sfRenderWindow *window,
game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window, game);

    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(boutton->rect)) == sfTrue) {
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue) {
            boutton->is_on = sfTrue;
        } else if (boutton->is_on == sfTrue) {
            boutton->is_on = sfFalse;
            game->game_status = START;
            update_pos_boutons(game->bouttons.startbouton, game);
        } else
            boutton->is_on = sfFalse;
    } else
        boutton->is_on = sfFalse;
}

int go_pause_cond(int id, game_t *game, sfRenderWindow *window, int i)
{
    if (game->game_status == GAME && i == 1
    && game->inputs[id].is_done == sfFalse) {
        game->game_status = PAUSE;
        sfView_setCenter(game->view, (sfVector2f){1280 / 2, 720 / 2});
        sfRenderWindow_setView(window, game->view);
        game->inputs[id].is_done = sfTrue;
        return 1;
    }
    return 0;
}

void go_pause(game_t *game, sfRenderWindow *window)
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
    if (go_pause_cond(id, game, window, i) == 1)
        return;
    if (game->game_status == PAUSE && i == 1 &&
    game->inputs[id].is_done == sfFalse) {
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
        window, game);
    }
    update_delta_time(game);
    go_pause(game, window);
    sfRenderWindow_display(window);
}
