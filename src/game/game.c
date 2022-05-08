/*
** EPITECH PROJECT, 2022
** game.c
** File description:
** game
*/

#include "rpg.h"
#include "map.h"
#include "my.h"
#include "macro_layer.h"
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
    game->enemies = malloc(sizeof(enemy_t *) * 2);
    game->enemies[0] = create_enemy((sfVector2f){1000, 1000});
    game->enemies[1] = NULL;
    sfView_setSize(game->view, (sfVector2f){1280, 720});
    sfView_setCenter(game->view, (sfVector2f){1280 / 2, 720 / 2});
    addbouton(game);
    addcomp(game);
    return game;
}

void the_game
(sfRenderWindow *window, sfEvent event, game_t *game, game_map_t *game_map)
{
    if (get_time_sec(game->clock) - game->last_time > 1 / FPS) {
        sfRenderWindow_clear(window, sfBlack);
        update_game(game);
        apply_game(window, game, game_map);
        game->last_time = get_time_sec(game->clock);
        go_pause(game);
        go_comp(game);
        go_inv(game);
        sfRenderWindow_display(window);
    }
}

void game_loop(sfRenderWindow *window, sfEvent event)
{
    game_t *game = create_game();
    game_map_t *game_map = generate_map();

    game->collisions = game_map->colision;
    while (sfRenderWindow_isOpen(window)) {
        game_event(window, event, game);
        if (game->game_status == START)
            main_menu(window, game);
        if (game->game_status == OPTION)
            option(window, game);
        if (game->game_status == GAME)
            the_game(window, event, game, game_map);
        if (game->game_status == PAUSE)
            pause_menu(window, game);
        if (game->game_status == END) {}
            //end_menu(window, game);
        if (game->game_status == INV)
            inv_menu(window, game, event);
        if (game->game_status == COMP)
            comp_menu(window, game);
    }
    sfTexture_destroy(game_map->sp);
    free_object(game_map->obj);
    for (int i = 0; i < SIZE_MAP_Y; i++)
        free(game_map->colision[i]);
    free(game_map->colision);
    free(game_map);
    free_game(game);
}
