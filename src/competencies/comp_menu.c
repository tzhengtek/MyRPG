/*
** EPITECH PROJECT, 2022
** comp.c
** File description:
** comp_menu
*/

#include "rpg.h"
#include <stdio.h>

void go_comp(game_t *game)
{
    int i = 0;
    int id = 0;
    for (int j = 0; game->inputs[j].action != null; j++) {
        if (game->inputs[j].action == keycomp
        && game->inputs[j].pressed == sfTrue) {
            i = 1;
            id = j;
        }
    }
    if (game->game_status == GAME && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = COMP;
        game->inputs[id].is_done = sfTrue;
        return;
    }
    if (game->game_status == COMP && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = GAME;
        game->inputs[id].is_done = sfTrue;
    }
}

void remove_buf(comp_t *comp, game_t *game)
{
    if (comp->hp != 0)
        game->player->hp -= comp->hp;
    if (comp->shield != 0)
        game->player->shield -= comp->shield;
    if (comp->invincible_dur != 0)
        game->player->invincible_dur -= comp->invincible_dur;
    if (comp->max_stamina != 0)
        game->player->max_stamina -= comp->max_stamina;
    if (comp->speed != 0)
        game->player->speed -= comp->speed;
    game->player->attack1->damage -= comp->damage1;
    game->player->attack2->damage -= comp->damage2;
    game->player->attack3->damage -= comp->damage3;
}

void check_comp_available(int id, game_t *game, comp_t **comp)
{
    int try_get_it = (comp[id]->is_take == sfTrue) ? id : 0;

    if (id == 0)
        return;
    if (try_get_it == 0)
        return;
    id -= 1;
    while (id >= 0) {
        if (comp[id]->is_take == sfFalse) {
            comp[try_get_it]->is_take = sfFalse;
            game->player->levl.ptc += comp[try_get_it]->cost_pc;
            printf("%d , %0.2f\n", try_get_it, comp[try_get_it]->damage1);
            printf("%d , %0.2f\n", try_get_it, comp[try_get_it]->damage2);
            printf("%d , %0.2f\n", try_get_it, comp[try_get_it]->damage3);
            printf("b %0.2f\n", game->player->attack1->damage);
            printf("b %0.2f\n", game->player->attack2->damage);
            printf("b %0.2f\n", game->player->attack3->damage);
            remove_buf(comp[try_get_it], game);
            printf("a %0.2f\n", game->player->attack1->damage);
            printf("a %0.2f\n", game->player->attack2->damage);
            printf("a %0.2f\n", game->player->attack3->damage);
            return;
        }
        id--;
    }
}

void comp_menu(sfRenderWindow *window, game_t *game, sfEvent event)
{
    sfRenderWindow_clear(window, sfBlack);
    for (int i = 0; game->comps.damage[i] != NULL; i++) {
        sfRenderWindow_drawRectangleShape(window,
        game->comps.damage[i]->rect, NULL);
        game->comps.damage[i]->comp_carac(game->comps.damage[i],
        window, game);
        game->comps.damage[i]->get_comp(game->comps.damage[i],
        window, game);
        check_comp_available(i, game, game->comps.damage);
    }
    for (int i = 0; game->comps.tank[i] != NULL; i++) {
        sfRenderWindow_drawRectangleShape(window,
        game->comps.tank[i]->rect, NULL);
        game->comps.tank[i]->comp_carac(game->comps.tank[i],
        window, game);
        game->comps.tank[i]->get_comp(game->comps.tank[i],
        window, game);
        check_comp_available(i, game, game->comps.tank);
    }
    for (int i = 0; game->comps.special[i] != NULL; i++) {
        sfRenderWindow_drawRectangleShape(window,
        game->comps.special[i]->rect, NULL);
        game->comps.special[i]->comp_carac(game->comps.special[i],
        window, game);
        game->comps.special[i]->get_comp(game->comps.special[i],
        window, game);
        check_comp_available(i, game, game->comps.special);
    }
    update_delta_time(game);
    go_comp(game);
    sfRenderWindow_display(window);
}
