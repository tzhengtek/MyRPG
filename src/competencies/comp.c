/*
** EPITECH PROJECT, 2022
** comp_bouttons
** File description:
** comp_buttons
*/

#include "rpg.h"
#include "my.h"
#include <stdio.h>
#include <stdlib.h>
#include "boutons_macro.h"

void remove_buf(comp_t *comp, game_t *game)
{
    if (comp->hp != 0)
        game->player->hp -= comp->hp;
    if (comp->shield != 0)
        game->player->shield -= comp->shield;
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
            remove_buf(comp[try_get_it], game);
            return;
        }
        id--;
    }
}

void display_comp(comp_t *comp, sfRenderWindow *window,
game_t *game)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    sfVector2f mouse_pos = mouse_position(window, game);

    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(comp->rect)) == sfTrue) {
        sfRectangleShape_setPosition(rect,
        (sfVector2f){comp->pos.x + 20, comp->pos.y});
        sfRectangleShape_setFillColor(rect, sfBlue);
        sfRectangleShape_setSize(rect, (sfVector2f){205, 125});
        sfRenderWindow_drawRectangleShape(window, rect, NULL);
        print_comp_stat(comp, window, game);
        sfRectangleShape_destroy(rect);
    }
}

void get_comp_buf(comp_t *cp, sfRenderWindow *window,
game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window, game);

    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(cp->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            cp->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && cp->is_on == sfTrue && cp->is_take == sfFalse
    && game->player->levl.ptc >= cp->cost_pc) {
        cp->is_take = sfTrue;
        game->player->max_stamina += cp->max_stamina;
        game->player->speed += cp->speed;
        game->player->levl.ptc -= cp->cost_pc;
        game->player->attack1->damage += cp->damage1;
        game->player->attack2->damage += cp->damage2;
        game->player->attack3->damage += cp->damage3;
        game->player->hp += cp->hp;
        game->player->shield += cp->shield;
    }
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse && cp->is_on == sfTrue)
    cp->is_on = sfFalse;
}
