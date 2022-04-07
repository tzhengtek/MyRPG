/*
** EPITECH PROJECT, 2022
** apply_game.c
** File description:
** apply_game
*/

#include "rpg.h"

void apply_game(sfRenderWindow *window, game_t *game)
{
    if (game->player->invincible == sfTrue)
        sfRectangleShape_setFillColor(game->player->obj->rect, sfBlue);
    else
        sfRectangleShape_setFillColor(game->player->obj->rect, sfRed);
    sfRenderWindow_drawRectangleShape(window, game->player->obj->rect, NULL);
    apply_bar(game->player->stamina_bar, window);
    for (int i = 0; game->player->attack1->show[i] != NULL; i++) {
        if (game->player->attack1->state == active_hitbox)
            sfRenderWindow_drawCircleShape
                (window, game->player->attack1->show[i], NULL);
    }
    for (int i = 0; game->player->attack2->show[i] != NULL; i++) {
        if (game->player->attack2->state == active_hitbox)
            sfRenderWindow_drawCircleShape
                (window, game->player->attack2->show[i], NULL);
    }
    for (int i = 0; game->player->attack3->show[i] != NULL; i++) {
        if (game->player->attack3->state == active_hitbox)
            sfRenderWindow_drawCircleShape
                (window, game->player->attack3->show[i], NULL);
    }
}
