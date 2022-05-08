/*
** EPITECH PROJECT, 2022
** game.c
** File description:
** game
*/

#include "rpg.h"
#include "my.h"
#include <stdlib.h>
#include <stdio.h>

game_t *create_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    if (game == NULL)
        return NULL;
    game->clock = sfClock_create();
    game->last_time = 0;
    game->inputs = create_inputs();
    game->player = create_player();
    game->soundvolume = 50.0;
    game->music_volume = 50.0;
    game->game_status = START;
    game->view = sfView_create();
    init_item_use(game);
    init_inv(game);
    addbouton(game);
    sfView_setSize(game->view, (sfVector2f){1280, 720});
    sfView_setCenter(game->view, (sfVector2f){1280 / 2, 720 / 2});
    addcomp(game);
    return game;
}

void the_game(sfRenderWindow *window, sfEvent event, game_t *game)
{
    if (get_time_sec(game->clock) - game->last_time > 1 / FPS) {
        sfRenderWindow_clear(window, sfRed);
        update_game(game);
        apply_game(window, game);
        game->last_time = get_time_sec(game->clock);
        use_item(game);
        go_pause(game, window);
        go_comp(game, window);
        go_inv(game, window);
        update_equip(game, window);
        sfRenderWindow_display(window);
    }
}

void game_loop(sfRenderWindow *window, sfEvent event)
{
    game_t *game = create_game();

    while (sfRenderWindow_isOpen(window)) {
        game_event(window, event, game);
        if (game->game_status == START)
            main_menu(window, game);
        if (game->game_status == OPTION)
            option(window, game);
        if (game->game_status == GAME)
            the_game(window, event, game);
        if (game->game_status == PAUSE)
            pause_menu(window, game);
        if (game->game_status == END) {}
            //end_menu(window, game);
        if (game->game_status == INV)
            inv_menu(window, game, event);
        if (game->game_status == COMP)
            comp_menu(window, game);
    }
    free_game(game);
}
