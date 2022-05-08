/*
** EPITECH PROJECT, 2022
** game.c
** File description:
** game
*/

#include "dialogue.h"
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
    game->spritesheet =
        sfTexture_createFromFile("assets/textures/spritesheet.png", NULL);
    game->dialogue = create_dialogue();
    game->clock = sfClock_create();
    game->last_time = 0;
    game->inputs = create_inputs();
    game->player = create_player(game);
    game->soundvolume = 50.0;
    game->music_volume = 50.0;
    game->game_status = START;
    game->view = sfView_create();
    game->enemies = malloc(sizeof(enemy_t *) * 1);
    game->enemies[0] = NULL;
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
        for (int i = 1; game_map->obj[i] != NULL; i++)
            draw_layer(game_map->obj[i], window, game);
        display_dialogue(window, game_map, game);
        sfRenderWindow_display(window);
    }
}

void game_loop(sfRenderWindow *window, sfEvent event)
{
    game_t *game = create_game();
    game_map_t *game_map = generate_map();

    game->player->obj->pos.x = 900;
    game->player->obj->pos.y = 900;

    game->collisions = game_map->final_colision;
    game->collisions = game_map->final_colision;
    spawn_random_enemies(game, NB_ENEMIES);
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
    free_game(game, game_map);
}
