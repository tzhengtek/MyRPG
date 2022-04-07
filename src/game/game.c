/*
** EPITECH PROJECT, 2022
** game.c
** File description:
** game
*/

#include "rpg.h"
#include <stdlib.h>

game_t *create_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    if (game == NULL)
        return NULL;
    game->clock = sfClock_create();
    game->last_time = 0;
    game->inputs = create_inputs();
    game->player = create_player();
    game->game_status = START;
    addbouton(game);
    return game;
}

void free_game(game_t *game)
{
    sfClock_destroy(game->clock);
    free(game->inputs);
    free(game->bouttons.startbouton[0]);
    free(game->bouttons.startbouton[1]);
    free(game->bouttons.startbouton[2]);
    free(game->bouttons.setingsbouton[0]);
    free(game->bouttons.setingsbouton);
    free(game->bouttons.startbouton);
    free_player(game->player);
    free(game);
}

void the_game(sfRenderWindow *window, sfEvent event, game_t *game)
{
    if (get_time_sec(game->clock) - game->last_time > 1 / FPS) {
        sfRenderWindow_clear(window, sfBlack);
        update_game(game);
        apply_game(window, game);
        game->last_time = get_time_sec(game->clock);
        go_pause(game);
        sfRenderWindow_display(window);
    }
}

void game_loop(sfRenderWindow *window, sfEvent event)
{
    game_t *game = create_game();

    change_input(window, game, &game->inputs[4]);
    while (sfRenderWindow_isOpen(window)) {
        game_event(window, event, game);
        if (game->game_status == START)
            main_menu(window, game, event);
        if (game->game_status == OPTION)
            option(window, game, event);
        if (game->game_status == GAME)
            the_game(window, event, game);
        if (game->game_status == PAUSE)
            pause_menu(window, game, event);
        if (game->game_status == END) {}
            //end_menu(window, game);
        if (game->game_status == INV) {}
        if (game->game_status == COMP) {}
    }
    free_game(game);
}
