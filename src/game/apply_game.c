/*
** EPITECH PROJECT, 2022
** apply_game.c
** File description:
** apply_game
*/

#include "rpg.h"

void apply_game(sfRenderWindow *window, game_t *game)
{
    sfRectangleShape *hitbox = sfRectangleShape_create();
    sfRectangleShape_setPosition(hitbox, (sfVector2f){game->player->hitbox.left, game->player->hitbox.top});
    sfRectangleShape_setSize(hitbox, (sfVector2f){game->player->hitbox.width, game->player->hitbox.height});
    sfRectangleShape_setFillColor(hitbox, (sfColor){0, 0, 255, 75});
    // if (game->player->invincible == sfTrue)
    //     sfRectangleShape_setFillColor(game->player->obj->rect, sfBlue);
    // else
    //     sfRectangleShape_setFillColor(game->player->obj->rect, sfRed);
    sfRenderWindow_drawRectangleShape(window, game->player->obj->rect, NULL);
    apply_bar(game, game->player->stamina_bar, window);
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
    apply_particles(window, game, game->player->walk_particle);
    sfRenderWindow_drawRectangleShape(window, hitbox, NULL);
    sfView_setCenter(game->view, (sfVector2f){game->player->obj->pos.x + (P_SIZE / 2), game->player->obj->pos.y + (P_SIZE / 2)});
    sfRenderWindow_setView(window, game->view);
    sfRectangleShape_destroy(hitbox);
}
