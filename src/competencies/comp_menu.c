/*
** EPITECH PROJECT, 2022
** comp.c
** File description:
** comp_menu
*/

#include "rpg.h"
#include <stdio.h>

static void tank_loop(sfRenderWindow *window, game_t *game)
{

    for (int i = 0; game->comps.damage[i] != NULL; i++) {
        game->comps.damage[i]->comp_carac(game->comps.damage[i],
        window, game);
        game->comps.damage[i]->get_comp(game->comps.damage[i],
        window, game);
        check_comp_available(i, game, game->comps.damage);
    }
}

static void damage_loop(sfRenderWindow *window, game_t *game)
{
    for (int i = 0; game->comps.damage[i] != NULL; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->comps.damage[i]->rect, NULL);
    for (int i = 0; game->comps.tank[i] != NULL; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->comps.tank[i]->rect, NULL);
    for (int i = 0; game->comps.special[i] != NULL; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->comps.special[i]->rect, NULL);
    for (int i = 0; game->comps.tank[i] != NULL; i++) {
        game->comps.tank[i]->comp_carac(game->comps.tank[i],
        window, game);
        game->comps.tank[i]->get_comp(game->comps.tank[i],
        window, game);
        check_comp_available(i, game, game->comps.tank);
    }
}

static void special_loop(sfRenderWindow *window, game_t *game)
{
    for (int i = 0; game->comps.special[i] != NULL; i++) {
        game->comps.special[i]->comp_carac(game->comps.special[i],
        window, game);
        game->comps.special[i]->get_comp(game->comps.special[i],
        window, game);
        check_comp_available(i, game, game->comps.special);
    }
}

void comp_menu(sfRenderWindow *window, game_t *game)
{
    sfRenderWindow_clear(window, sfBlack);
    display_stat(window, game);
    damage_loop(window, game);
    special_loop(window, game);
    tank_loop(window, game);
    update_delta_time(game);
    go_comp(game, window);
    sfRenderWindow_display(window);
}
