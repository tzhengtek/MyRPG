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
    button_t *comp_display;
    sfVector2f mouse_pos = mouse_position(window);

    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(comp->rect)) == sfTrue) {
        comp_display = creat_button(sfRectangleShape_create(),
        (sfIntRect){0, 0, 50, 50}, (sfVector2f){comp->pos.x + 60, comp->pos.y},
        sfTexture_createFromFile(SPRITE_SHEET, NULL));
        sfRenderWindow_drawRectangleShape(window, comp_display->rect, NULL);
        sfRectangleShape_destroy(comp_display->rect);
        free(comp_display);
    }
}

void get_comp_buf(comp_t *cp, sfRenderWindow *window,
game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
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
