/*
** EPITECH PROJECT, 2022
** apply_game.c
** File description:
** apply_game
*/

#include "map.h"
#include "rpg.h"
#include "macro_layer.h"

void update_camera(sfRenderWindow *window, game_t *game)
{
    sfVector2f cam = {(int)(game->player->obj->pos.x + (P_SIZE / 2)),
                        (int)(game->player->obj->pos.y + (P_SIZE / 2))};

    sfView_setCenter(game->view, cam);
    sfRenderWindow_setView(window, game->view);
}

sfVector2f get_pos_camera(game_t *game)
{
    sfVector2f pos = sfView_getCenter(game->view);

    pos.x -= (WIDTH / 2);
    pos.y -= (HEIGHT / 2);
    return pos;
}

void cond_draw_upper_layer
(game_t *game, sfRenderWindow *window, float y, bool *is_display)
{
    if (game->player->legs.top < y + SIZE && *is_display == false) {
        sfRenderWindow_drawRectangleShape
            (window, game->player->obj->rect, NULL);
        *is_display = true;
    }
}

void draw_upper_layer(tile_t **obj, sfRenderWindow *window, game_t *game)
{
    float x = 0;
    float y = 0;
    sfVector2f pos = get_pos_camera(game);
    sfIntRect rectangle = {pos.x, pos.y, WIDTH, HEIGHT};
    sfIntRect rect;
    bool is_display = false;
    for (int j = 0; obj[j] != NULL; j++) {
        x = obj[j]->obj->pos.x * SIZE;
        y = obj[j]->obj->pos.y * SIZE;
        rect = (sfIntRect) {x, y, SIZE, SIZE};
        if (collide_rects
                (pos, rectangle, (sfVector2f) {x, y}, rect) == sfTrue) {
            sfRectangleShape_setPosition
                (obj[j]->obj->rect, (sfVector2f){x, y});
            sfRenderWindow_drawRectangleShape(window, obj[j]->obj->rect, NULL);
            cond_draw_upper_layer(game, window, y, &is_display);
        }
    }
    if (is_display == false)
        sfRenderWindow_drawRectangleShape(window, game->player->obj->rect, NULL);
}

void apply_game(sfRenderWindow *window, game_t *game, game_map_t *game_map)
{
    sfRectangleShape *enemy = sfRectangleShape_create();
    update_camera(window, game);
    draw_layer(game_map->obj[0], window, game);
    // sfRectangleShape_setPosition(legs, (sfVector2f){game->player->legs.left, game->player->legs.top});
    // sfRectangleShape_setSize(legs, (sfVector2f){game->player->legs.width, game->player->legs.height});
    // sfRectangleShape_setFillColor(legs, (sfColor){0, 0, 255, 75});
    sfRectangleShape_setPosition(enemy, (sfVector2f){game->enemies[0]->hitbox.left, game->enemies[0]->hitbox.top});
    sfRectangleShape_setSize(enemy, (sfVector2f){game->enemies[0]->hitbox.width, game->enemies[0]->hitbox.height});
    sfRectangleShape_setFillColor(enemy, (sfColor){0, 0, 255, 75});
    // if (game->player->invincible == sfTrue)
    //     sfRectangleShape_setFillColor(game->player->obj->rect, sfBlue);
    // else
    //     sfRectangleShape_setFillColor(game->player->obj->rect, sfRed);

    // sfRenderWindow_drawRectangleShape(window, game->player->obj->rect, NULL);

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
    for (int i = 0; game->enemies[i] != NULL; i++) {
        if (game->enemies[i]->hp > 0)
            sfRenderWindow_drawRectangleShape
                (window, game->enemies[i]->obj->rect, NULL);
    }
    for (int i = 1; game_map->obj[i] != NULL; i++)
        draw_upper_layer(game_map->obj[i], window, game);
    apply_bar(game, game->player->stamina_bar, window);
    sfRenderWindow_drawRectangleShape(window, enemy, NULL);
    sfRectangleShape_destroy(enemy);
}
