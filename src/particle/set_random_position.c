/*
** EPITECH PROJECT, 2022
** set_random_position.c
** File description:
** set_random_position
*/

#include <math.h>
#include <stdlib.h>
#include "rpg.h"

static void set_random_position_left(sfRectangleShape *shape, player_t *player)
{
    sfVector2f pos = {0, 0};

    pos.x = player->hitbox.left + 2;
    pos.x -= (rand() % 5);
    pos.y = player->hitbox.top + player->hitbox.height - 3;
    pos.y -= (rand() % 5);
    sfRectangleShape_setPosition(shape, pos);
}

static void set_random_position_right
(sfRectangleShape *shape, player_t *player)
{
    sfVector2f pos = {0, 0};

    pos.x = player->hitbox.left + player->hitbox.width - 2;
    pos.x -= (rand() % 5);
    pos.y = player->hitbox.top + player->hitbox.height - 3;
    pos.y -= (rand() % 5);
    sfRectangleShape_setPosition(shape, pos);
}

static void set_random_position_down(sfRectangleShape *shape, player_t *player)
{
    sfVector2f pos = {0, 0};

    pos.x = player->hitbox.left + (player->hitbox.width / 2) + 2;
    pos.x -= (rand() % 5);
    pos.y = player->hitbox.top + 3;
    pos.y -= (rand() % 5);
    sfRectangleShape_setPosition(shape, pos);
}

static void set_random_position_up(sfRectangleShape *shape, player_t *player)
{
    sfVector2f pos = {0, 0};

    pos.x = player->hitbox.left + (player->hitbox.width / 2) + 2;
    pos.x -= (rand() % 5);
    pos.y = player->hitbox.top + player->hitbox.height - 3;
    pos.y -= (rand() % 5);
    sfRectangleShape_setPosition(shape, pos);
}

void set_random_position(sfRectangleShape *shape, player_t *player)
{
    if (fabs(player->obj->vel.x) >= fabs(player->obj->vel.y)) {
        if (player->obj->vel.x > 0)
            set_random_position_left(shape, player);
        else
            set_random_position_right(shape, player);
    } else {
        if (player->obj->vel.y > 0)
            set_random_position_down(shape, player);
        else
            set_random_position_up(shape, player);
    }
}
