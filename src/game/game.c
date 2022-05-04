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
    sfView_setSize(game->view, (sfVector2f){1280, 720});
    sfView_setCenter(game->view, (sfVector2f){1280 / 2, 720 / 2});
    addbouton(game);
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
        go_pause(game);
        go_comp(game);
        go_inv(game);
        my_printf("STAT\n");
        my_printf("DAMAGE\n");
        my_printf("C1 = %1.2f, ", game->player->attack1->damage);
        my_printf("C2 = %1.2f, ", game->player->attack2->damage);
        my_printf("C3 = %1.2f\n", game->player->attack3->damage);
        my_printf("TANKIE\n");
        my_printf("hp = %1.2f, ", game->player->hp);
        my_printf("armor = %1.2f\n", game->player->shield);
        my_printf("SPECIAL\n");
        my_printf("speed = %1.2f, ", game->player->speed);
        my_printf("max_stamina = %1.2f\n", game->player->max_stamina);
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
