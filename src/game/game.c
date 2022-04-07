/*
** EPITECH PROJECT, 2022
** game.c
** File description:
** game
*/

#include "aldric.h"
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
    return game;
}

void free_game(game_t *game)
{
    sfClock_destroy(game->clock);
    free(game->inputs);
    free(game);
}

void game_loop(sfRenderWindow *window, sfEvent event)
{
    game_t *game = create_game();

    enemy_t *enemy = create_enemy();

    while (sfRenderWindow_isOpen(window)) {
        game_event(window, event, game);
        if (get_time_sec(game->clock) - game->last_time > 1 / FPS) {
            sfRenderWindow_clear(window, sfBlack);
            update_game(game);
            sfRenderWindow_drawRectangleShape(window, enemy->obj->rect, NULL);
            apply_game(window, game);
            game->last_time = get_time_sec(game->clock);
            sfRenderWindow_display(window);
        }
    }
    free_game(game);
}
