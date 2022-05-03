/*
** EPITECH PROJECT, 2022
** game.c
** File description:
** game
*/

#include "rpg.h"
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
    addbouton(game);
    addcomp(game);
    return game;
}

void the_game(sfRenderWindow *window, sfEvent event, game_t *game)
{
    if (get_time_sec(game->clock) - game->last_time > 1 / FPS) {
        sfRenderWindow_clear(window, sfBlack);
        update_game(game);
        apply_game(window, game);
        game->last_time = get_time_sec(game->clock);
        go_pause(game);
        go_comp(game);
        go_inv(game);
        printf("STAT\n");
        printf("DAMAGE\n");
        printf("C1 = %1.2f, ", game->player->attack1->damage);
        printf("C2 = %1.2f, ", game->player->attack2->damage);
        printf("C3 = %1.2f\n", game->player->attack3->damage);
        printf("TANKIE\n");
        printf("hp = %1.2f, ", game->player->hp);
        printf("armor = %1.2f\n", game->player->shield);
        printf("SPECIAL\n");
        printf("speed = %1.2f, ", game->player->speed);
        printf("invincible_dur = %1.2f, ", game->player->invincible_dur);
        printf("max_stamina = %1.2f\n", game->player->max_stamina);
        sfRenderWindow_display(window);
    }
}

void game_loop(sfRenderWindow *window, sfEvent event)
{
    game_t *game = create_game();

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
        if (game->game_status == INV)
            inv_menu(window, game, event);
        if (game->game_status == COMP)
            comp_menu(window, game, event);
    }
    free_game(game);
}
