/*
** EPITECH PROJECT, 2022
** free_game.c
** File description:
** free_game
*/

#include "rpg.h"
#include <stdlib.h>

//penser à destroye les rectengle shape

void free_button(game_t *game)
{
    for (int i = 0; game->bouttons.setingsbouton[i] != NULL; i++) {
        sfRectangleShape_destroy(game->bouttons.setingsbouton[i]->rect);
        free(game->bouttons.setingsbouton[i]);
    }
    free(game->bouttons.setingsbouton);
    for (int i = 0; game->bouttons.startbouton[i] != NULL; i++) {
        sfRectangleShape_destroy(game->bouttons.startbouton[i]->rect);
        free(game->bouttons.startbouton[i]);
    }
    free(game->bouttons.startbouton);
    for (int i = 0; game->bouttons.pausebouton[i] != NULL; i++) {
        sfRectangleShape_destroy(game->bouttons.pausebouton[i]->rect);
        free(game->bouttons.pausebouton[i]);
    }
    free(game->bouttons.pausebouton);
}

void free_game(game_t *game)
{
    sfClock_destroy(game->clock);
    free(game->inputs);
    free_button(game);
    free_player(game->player);
    free(game);
}
