/*
** EPITECH PROJECT, 2022
** apply_game.c
** File description:
** apply_game
*/

#include "map.h"
#include "rpg.h"

void update_camera(sfRenderWindow *window, game_t *game)
{
    sfVector2f cam = {(int)(game->player->obj->pos.x + (P_SIZE / 2)),
                        (int)(game->player->obj->pos.y + (P_SIZE / 2))};

    sfView_setCenter(game->view, cam);
    sfRenderWindow_setView(window, game->view);
}

void apply_game(sfRenderWindow *window, game_t *game, game_map_t *game_map)
{
    sfRectangleShape *legs = sfRectangleShape_create();
    update_camera(window, game);
    draw_layer(game_map->obj[0], window, game);
    sfRectangleShape_setPosition(legs, (sfVector2f){game->player->legs.left, game->player->legs.top});
    sfRectangleShape_setSize(legs, (sfVector2f){game->player->legs.width, game->player->legs.height});
    sfRectangleShape_setFillColor(legs, (sfColor){0, 0, 255, 75});
    // if (game->player->invincible == sfTrue)
    //     sfRectangleShape_setFillColor(game->player->obj->rect, sfBlue);
    // else
    //     sfRectangleShape_setFillColor(game->player->obj->rect, sfRed);
    sfRenderWindow_drawRectangleShape(window, game->player->obj->rect, NULL);
    apply_bar(game, game->player->stamina_bar, window);
    // for (int i = 0; game->player->attack1->show[i] != NULL; i++) {
    //     if (game->player->attack1->state == active_hitbox)
    //         sfRenderWindow_drawCircleShape
    //             (window, game->player->attack1->show[i], NULL);
    // }
    // for (int i = 0; game->player->attack2->show[i] != NULL; i++) {
    //     if (game->player->attack2->state == active_hitbox)
    //         sfRenderWindow_drawCircleShape
    //             (window, game->player->attack2->show[i], NULL);
    // }
    for (int i = 0; game->player->attack3->show[i] != NULL; i++) {
        if (game->player->attack3->state == active_hitbox)
            sfRenderWindow_drawCircleShape
                (window, game->player->attack3->show[i], NULL);
    }
    apply_particles(window, game, game->player->walk_particle);
    sfRenderWindow_drawRectangleShape(window, legs, NULL);
    sfRectangleShape_destroy(legs);
}
