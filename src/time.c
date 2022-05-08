/*
** EPITECH PROJECT, 2022
** get_time_sec.c
** File description:
** get_time_sec
*/

#include <SFML/Graphics.h>
#include "rpg.h"

float get_time_sec(sfClock *clock)
{
    sfTime time;
    float seconds = 0.0;
    time = sfClock_getElapsedTime(clock);
    seconds = time.microseconds / 1000000.0;
    return seconds;
}

void update_delta_time(game_t *game)
{
    game->player->dtime = get_time_sec(game->clock);
    for (int i = 0; game->enemies[i] != NULL; i++)
        game->enemies[i]->dtime = get_time_sec(game->clock);
}
