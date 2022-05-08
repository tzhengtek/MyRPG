/*
** EPITECH PROJECT, 2022
** inventory_map
** File description:
** menu_inv
*/

#include "rpg.h"
#include <stdio.h>
#include <stdlib.h>

void go_inv(game_t *game, sfRenderWindow *window)
{
    int i = 0;
    int id = 0;

    for (int j = 0; game->inputs[j].action != null; j++) {
        if (game->inputs[j].action == keyinv
        && game->inputs[j].pressed == sfTrue) {
            i = 1;
            id = j;
        }
    }
    if (game->game_status == GAME && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = INV;
        sfView_setCenter(game->view, (sfVector2f){1280 / 2, 720 / 2});
        sfRenderWindow_setView(window, game->view);
        game->inputs[id].is_done = sfTrue;
        return;
    }
    if (game->game_status == INV && i == 1 && game->inputs[id].is_done == sfFalse) {
        game->game_status = GAME;
        game->inputs[id].is_done = sfTrue;
    }
}

sfBool check_movable(inv_item_t **item, int id)
{
    for (int i = id - 1; i >= 0; i--)
        if (item[i]->item->is_on == sfTrue)
            return sfFalse;
    for (int i = id + 1; item[i] != NULL; i++)
        if (item[i]->item->is_on == sfTrue)
            return sfFalse;
    return sfTrue;
}

void follow_mouse(inv_item_t **item, sfRenderWindow *window,
game_t *game, int id)
{
    sfVector2f mouse_pos = mouse_position(window, game);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(item[id]->item->rectshape)) == sfTrue
    && check_movable(item, id) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            item[id]->item->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && item[id]->item->is_on == sfTrue) {
        for (int i = 0; game->inv.place[i] != NULL ; i++) {
            if (is_in_square(mouse_pos,
            sfRectangleShape_getGlobalBounds(game->inv.place[i]->rect))
            && game->inv.place[i]->is_occup == sfFalse) {
                item[id]->item->pos = game->inv.place[i]->pos;
                sfRectangleShape_setPosition(item[id]->item->rectshape, item[id]->item->pos);
                return;
            } else {
                item[id]->item->pos.y = mouse_pos.y;
                item[id]->item->pos.x = mouse_pos.x;
            }
            game->inv.is_move = sfTrue;
        }
    }
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    item[id]->item->is_on == sfTrue) {
        item[id]->item->is_on = sfFalse;
        game->inv.is_move = sfTrue;
    }
    sfRectangleShape_setPosition(item[id]->item->rectshape, item[id]->item->pos);
}

void update_equip(game_t *game, sfRenderWindow *window)
{
    sfVector2f view = {sfView_getCenter(game->view).x - WIDTH / 2,
    sfView_getCenter(game->view).y - HEIGHT / 2};
    for (int i = 0; game->item_equip_g[i] != NULL; i++) {
        game->item_equip_g[i]->item_use->item->type = game->inv.itemequip[i]->item->type;
        game->item_equip_g[i]->item_use->item_id = game->inv.itemequip[i]->item_id;
        game->item_equip_g[i]->item_use->nbr = game->inv.itemequip[i]->nbr;
        game->item_equip_g[i]->item_use->max = game->inv.itemequip[i]->max;
        if (game->item_equip_g[i]->item_use->item->type == hp_pot) {
            game->item_equip_g[i]->item_use->item->rect_sprit = (sfIntRect){0, 960, 16, 16};
            sfRectangleShape_setTextureRect(game->item_equip_g[i]->item_use->item->rectshape, game->item_equip_g[i]->item_use->item->rect_sprit);
        }
        if (game->item_equip_g[i]->item_use->item->type == dmg_pot) {
            game->item_equip_g[i]->item_use->item->rect_sprit = (sfIntRect){16, 960, 16, 16};
            sfRectangleShape_setTextureRect(game->item_equip_g[i]->item_use->item->rectshape, game->item_equip_g[i]->item_use->item->rect_sprit);
        }
        sfRectangleShape_setPosition(game->item_equip_g[i]->item_place->rect,
        (sfVector2f){game->item_equip_g[i]->item_place->pos.x + view.x, game->item_equip_g[i]->item_place->pos.y + view.y});
        sfRenderWindow_drawRectangleShape(window, game->item_equip_g[i]->item_place->rect, NULL);
        if (game->item_equip_g[i]->item_use->item->type != none) {
            game->item_equip_g[i]->item_use->item->rectshape = sfRectangleShape_copy(game->inv.itemequip[i]->item->rectshape);
            sfRectangleShape_setPosition(game->item_equip_g[i]->item_use->item->rectshape,
            (sfVector2f){game->item_equip_g[i]->item_use->item->pos.x + view.x, game->item_equip_g[i]->item_use->item->pos.y + view.y});
            sfRenderWindow_drawRectangleShape(window, game->item_equip_g[i]->item_use->item->rectshape, NULL);
        }
    }
}

void handling_intem_in_inv(sfRenderWindow *window, game_t *game)
{
    char *nbr_pot = malloc(sizeof(char) + 2);
    for (int i = 0; game->inv.iteminv[i] != NULL; i++) {
        if (game->inv.iteminv[i]->item->type != none) {
            sfRenderWindow_drawRectangleShape(window,
            game->inv.iteminv[i]->item->rectshape, NULL);
            game->inv.iteminv[i]->deplace_in_inv(game->inv.iteminv,
            window, game, i);
        }
        if (game->inv.iteminv[i]->item->type == hp_pot) {
            game->inv.iteminv[i]->item->rect_sprit = (sfIntRect){0, 960, 16, 16};
            sfRectangleShape_setTextureRect(game->inv.iteminv[i]->item->rectshape, game->inv.iteminv[i]->item->rect_sprit);
        }
        if (game->inv.iteminv[i]->item->type == dmg_pot) {
            game->inv.iteminv[i]->item->rect_sprit = (sfIntRect){16, 960, 16, 16};
            sfRectangleShape_setTextureRect(game->inv.iteminv[i]->item->rectshape, game->inv.iteminv[i]->item->rect_sprit);
        }
    }
    for (int i = 0; game->inv.itemequip[i] != NULL; i++) {
        if (game->inv.itemequip[i]->item->type != none) {
            sfRenderWindow_drawRectangleShape(window,
            game->inv.itemequip[i]->item->rectshape, NULL);
        }
        if (game->inv.itemequip[i]->item_id != -1) {
            (game->inv.itemequip[i]->item->type
            = game->inv.iteminv[game->inv.itemequip[i]->item_id]->item->type);
        } else
        game->inv.itemequip[i]->item->type = none;
    }
    free(nbr_pot);
}

int check_occup_cond(game_t *game, int i)
{
    for (int j = 0; j != 8; j++) {
        if (game->inv.place[i]->pos.x == game->inv.iteminv[j]->item->pos.x
        && game->inv.place[i]->pos.y == game->inv.iteminv[j]->item->pos.y
        && game->inv.iteminv[j]->item->type != none
        && game->inv.iteminv[j]->item->is_on == sfFalse) {
            game->inv.place[i]->is_occup = sfTrue;
            game->inv.place[i]->id = j;
            return 1;
        } else
            game->inv.place[i]->is_occup = sfFalse;
    }
    return 0;
}

sfBool equi_cond(game_t *game, int i)
{
    if (game->inv.iteminv[i]->item->type == none
    || game->inv.iteminv[i]->item->is_on != sfFalse) {
        return sfFalse;
    }
    return sfTrue;
}

void remove_equip(game_t *game, int i)
{
    for (int j = 0; game->inv.itemequip[j] != NULL; j++)
        if (game->inv.itemequip[j]->item_id == i) {
            game->inv.itemequip[j]->item_id = -1;
            game->inv.iteminv[i]->is_equip = sfFalse;
            return;
        }
}

void add_equip(game_t *game, int i, int del)
{
    if (del == 1) {
        remove_equip(game, i);
        return;
    }
    for (int j = 0; game->inv.itemequip[j] != NULL; j++)
        if (game->inv.itemequip[j]->item_id == i)
            return;
    for (int j = 0; game->inv.itemequip[j] != NULL; j++)
        if (game->inv.itemequip[j]->item_id == -1) {
            game->inv.itemequip[j]->item_id = i;
            game->inv.iteminv[i]->is_equip = sfTrue;
            game->inv.itemequip[j]->nbr = game->inv.iteminv[i]->nbr;
            game->inv.itemequip[j]->max = game->inv.iteminv[i]->max;
            game->inv.itemequip[j]->item->spritesheet = game->inv.iteminv[i]->item->spritesheet;
            game->inv.itemequip[j]->item->rect_sprit = game->inv.iteminv[i]->item->rect_sprit;
            sfRectangleShape_setTexture(game->inv.itemequip[j]->item->rectshape, game->inv.itemequip[j]->item->spritesheet, 0);
            sfRectangleShape_setTextureRect(game->inv.itemequip[j]->item->rectshape, game->inv.itemequip[j]->item->rect_sprit);
            return;
        }
}

void equipe(sfRenderWindow *window, game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window, game);

    for (int i = 0; i != 8; i++) {
        if (is_in_square(mouse_pos,
        sfRectangleShape_getGlobalBounds(game->inv.iteminv[i]->item->rectshape)) == sfTrue)
            if ((sfMouse_isButtonPressed(sfMouseRight) == sfTrue))
                game->inv.iteminv[i]->can_equip = sfTrue;
        if(sfMouse_isButtonPressed(sfMouseRight) == sfFalse && game->inv.iteminv[i]->can_equip == sfTrue) {
            game->inv.iteminv[i]->can_equip = sfFalse;
            if (equi_cond(game, i) == sfTrue && game->inv.iteminv[i]->is_equip == sfTrue) {
                add_equip(game, i, 1);
                return;
            }
            if ((equi_cond(game, i) == sfTrue)) {
                add_equip(game, i, 0);
                return;
            }
            if (equi_cond(game, i) == sfFalse) {
                add_equip(game, i, 1);
                return;
            }
        }
    }
}

void check_occup(game_t *game)
{
    int veri_fill = 0;
    for (int i = 0; i != 8 ; i++) {
        veri_fill += check_occup_cond(game, i);
    }
    if (veri_fill == 8)
        game->inv.all_fill = sfTrue;
    else
        game->inv.all_fill = sfFalse;
}

int check_replace_cond(game_t *game, int i)
{
    for (int j = 0; j != 8; j++) {
        if ((game->inv.place[j]->pos.x == game->inv.iteminv[i]->item->pos.x
        && game->inv.place[j]->pos.y == game->inv.iteminv[i]->item->pos.y))
            return 0;
        if (game->inv.iteminv[i]->item->type == none
        || game->inv.iteminv[i]->item->is_on == sfTrue)
            return 0;
    }
    return 1;
}

void replace(game_t *game, int i)
{
    for (int j = 0; j != 8; j++) {
        if (game->inv.place[j]->is_occup == sfFalse) {
            game->inv.iteminv[i]->item->pos = game->inv.place[j]->pos;
            sfRectangleShape_setPosition(game->inv.iteminv[i]->item->rectshape,
            game->inv.iteminv[i]->item->pos);
            return;
        }
    }
}

void check_replace(game_t *game)
{
    for (int i = 0; i != 8 ; i++) {
        if (check_replace_cond(game, i) == 1) {
            replace(game, i);
        }
    }
}

void inv_menu(sfRenderWindow *window, game_t *game, sfEvent event)
{
    sfRenderWindow_clear(window, sfBlack);
    for (int i = 0; game->inv.place[i] != NULL; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->inv.place[i]->rect, NULL);
    for (int i = 0; game->inv.equip[i] != NULL; i++)
        sfRenderWindow_drawRectangleShape(window,
        game->inv.equip[i]->rect, NULL);
    check_occup(game);
    check_replace(game);
    equipe(window, game);
    handling_intem_in_inv(window, game);
    update_delta_time(game);
    go_inv(game, window);
    sfRenderWindow_display(window);
}
