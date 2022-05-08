/*
** EPITECH PROJECT, 2022
** spawn_random.c
** File description:
** spawn_random
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"
#include "rpg.h"

void cond_can_spawn
(sfVector2f pos, bool **collisions, sfVector2i coord, bool *c_spawn)
{
    sfIntRect enemy = {0, 0, E_SIZE.x, E_SIZE.y};
    sfIntRect block_hitbox = {0, 0, SIZE, SIZE};
    sfVector2f block_pos = {coord.x * SIZE, coord.y * SIZE};

    if (collisions[coord.y][coord.x] == true &&
        collide_rects(pos, enemy, block_pos, block_hitbox) == sfTrue) {
        *c_spawn = false;
    }
}

bool can_spawn(sfVector2f pos, bool **collisions, player_t *player)
{
    sfVector2i coord = {0, 0};
    bool c_spawn = true;

    for (coord.y = 0; coord.y < SIZE_MAP_Y + LIMIT_Y &&
                    c_spawn == true; coord.y++) {
        for (coord.x = 0; coord.x < SIZE_MAP_X + LIMIT_X &&
                        c_spawn == true; coord.x++) {
            cond_can_spawn(pos, collisions, coord, &c_spawn);
        }
    }
    if (c_spawn == false)
        return false;
    if (is_coll_rect_circ(player->hitbox, (circle_t){pos.x, pos.y, 850}))
        c_spawn = false;
    return c_spawn;
}

void check_spawn(game_t *game, int i)
{
    sfVector2f pos = {0, 0};
    int max_x = SIZE_MAP_X * SIZE - 600;
    int min_x = 600;
    int max_y = SIZE_MAP_Y * SIZE - 600;
    int min_y = 600;

    pos.x = (rand() % (max_x - min_x + 1) + min_x);
    pos.y = (rand() % (max_y - min_y + 1) + min_y);
    if (can_spawn(pos, game->collisions, game->player) == true) {
        game->enemies[i] = create_enemy(game, pos);
        game->enemies[i + 1] = NULL;
    } else
        check_spawn(game, i);
}

void spawn_random_enemies(game_t *game, int nb)
{
    free(game->enemies);
    game->enemies = malloc(sizeof(enemy_t *) * (nb + 1));
    for (int i = 0; i < nb; i++) {
        check_spawn(game, i);
    }
}
