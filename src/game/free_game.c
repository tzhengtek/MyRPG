/*
** EPITECH PROJECT, 2022
** free_game.c
** File description:
** free_game
*/

#include <stdlib.h>
#include "rpg.h"
#include "map.h"
#include "macro_layer.h"

//penser à destroye les rectengle shape

void free_button(game_t *game)
{
    for (int i = 0; game->bouttons.setingsbouton[i] != NULL; i++) {
        sfTexture_destroy(game->bouttons.setingsbouton[i]->spritesheet);
        sfRectangleShape_destroy(game->bouttons.setingsbouton[i]->rect);
        free(game->bouttons.setingsbouton[i]);
    }
    free(game->bouttons.setingsbouton);
    for (int i = 0; game->bouttons.startbouton[i] != NULL; i++) {
        sfTexture_destroy(game->bouttons.startbouton[i]->spritesheet);
        sfRectangleShape_destroy(game->bouttons.startbouton[i]->rect);
        free(game->bouttons.startbouton[i]);
    }
    free(game->bouttons.startbouton);
    for (int i = 0; game->bouttons.pausebouton[i] != NULL; i++) {
        sfTexture_destroy(game->bouttons.pausebouton[i]->spritesheet);
        sfRectangleShape_destroy(game->bouttons.pausebouton[i]->rect);
        free(game->bouttons.pausebouton[i]);
    }
    free(game->bouttons.pausebouton);
}

static int free_comp_dmg(allcomp_t comps, int d)
{
    if (comps.damage[d] != NULL) {
        free(comps.damage[d]->type);
        //sfTexture_destroy(comps.damage[*d]->spritesheet);
        sfRectangleShape_destroy(comps.damage[d]->rect);
        free(comps.damage[d]);
        d++;
    }
    return d;
}

static int free_comp_tank(allcomp_t comps, int t)
{
    if (comps.tank[t]!= NULL) {
        free(comps.tank[t]->type);
        //sfTexture_destroy(comps.tank[*t]->spritesheet);
        sfRectangleShape_destroy(comps.tank[t]->rect);
        free(comps.tank[t]);
        t++;
    }
    return t;
}

void free_comp(allcomp_t comps)
{
    int d = 0;
    int t = 0;
    int s = 0;

    while (comps.damage[d] != NULL
    || comps.tank[t]!= NULL || comps.special[s] != NULL) {
        d = free_comp_dmg(comps, d);
        t = free_comp_tank(comps, t);
        if (comps.special[s] != NULL) {
            free(comps.special[s]->type);
            //sfTexture_destroy(comps.special[s]->spritesheet);
            sfRectangleShape_destroy(comps.special[s]->rect);
            free(comps.special[s]);
            s++;
        }
    }
    free(comps.damage);
    free(comps.tank);
    free(comps.special);
}

void free_game(game_t *game, game_map_t *game_map)
{
    sfTexture_destroy(game_map->sp);
    free_object(game_map->obj);
    for (int i = 0; i < SIZE_MAP_Y + (2 * LIMIT_Y); i++)
        free(game_map->final_colision[i]);
    free(game_map->final_colision);
    free(game_map);
    destroy_dialogue(game->dialogue);
    sfClock_destroy(game->clock);
    free(game->inputs);
    free_button(game);
    free_comp(game->comps);
    free_player(game->player);
    for (int i = 0; game->enemies[i] != NULL; i++)
        free_enemy(game->enemies[i]);
    free(game->enemies);
    sfTexture_destroy(game->spritesheet);
    free(game);
}
