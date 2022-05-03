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

void display_comp(comp_t *comp, sfRenderWindow *window,
game_t *game)
{
    button_t *comp_display;
    sfVector2f mouse_pos = mouse_position(window);

    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(comp->rect)) == sfTrue) {
        comp_display = creat_button(sfRectangleShape_create(),
        (sfIntRect){0, 0, 50, 50}, (sfVector2f){comp->pos.x + 60, comp->pos.y});
        sfRenderWindow_drawRectangleShape(window, comp_display->rect, NULL);
        sfRectangleShape_destroy(comp_display->rect);
        free(comp_display);
    }
}

void special_comp(comp_t *comp, sfRenderWindow *window,
game_t *game)
{
    sfVector2f mouse_pos = mouse_position(window);
    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(comp->rect)) == sfTrue)
        if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue)
            comp->is_on = sfTrue;
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue
    && comp->is_on == sfTrue && comp->is_take == sfFalse
    && game->player->levl.ptc >= comp->cost_pc) {
        comp->is_take = sfTrue;
        game->player->invincible_dur += comp->invincible_dur;
        game->player->max_stamina += comp->max_stamina;
        game->player->speed += comp->speed;
        game->player->levl.ptc -= comp->cost_pc;
        game->player->attack1->damage += comp->damage1;
        game->player->attack2->damage += comp->damage2;
        game->player->attack3->damage += comp->damage3;
        game->player->hp += comp->hp;
        game->player->shield += comp->shield;
    }
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse &&
    comp->is_on == sfTrue)
    comp->is_on = sfFalse;
}

void init_comp_values(comp_t *comp)
{
    sfRectangleShape_setFillColor(comp->rect, sfRed);
    sfRectangleShape_setPosition(comp->rect, comp->pos);
    sfRectangleShape_setSize(comp->rect, (sfVector2f){40, 40});
    //sfRectangleShape_setTextureRect(boutton->rect, boutton->button);
}

comp_t *comp_creat(sfRectangleShape *rect, sfIntRect ctrect,
sfVector2f pos)//, sfTexture *Texture)
{
    comp_t *compt = malloc(sizeof(comp_t));
    compt->rect = rect;
    compt->pos = pos;
    //compt->spritesheet = Texture;
    compt->invincible_dur = 0;
    compt->max_stamina = 0;
    compt->speed = 0;
    compt->hp = 0;
    compt->shield = 0;
    compt->damage1 = 0.0;
    compt->damage2 = 0.0;
    compt->damage3 = 0.0;
    compt->unavailable = ctrect;
    compt->available = ctrect;
    compt->available.left += ctrect.width;
    compt->taken = ctrect;
    compt->taken.left += ctrect.width * 2;
    compt->is_on = sfFalse;
    compt->is_take = sfFalse;
    // sfRectangleShape_setTexture(rect, Texture, 0);
    init_comp_values(compt);
    sfRectangleShape_setOrigin(compt->rect, (sfVector2f){ctrect.width / 2,
    ctrect.height / 2});
    return compt;
}

comp_t **init_damage_comp(game_t *game)
{
    comp_t **damage = malloc(sizeof(comp_t*) * 6);
    damage[0] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){100, 200});
    damage[0]->comp_carac = display_comp;
    damage[0]->get_comp = special_comp;
    damage[0]->damage1 = 5.00;
    damage[0]->cost_pc = 1;
    damage[0]->type = my_strdup("damage");
    damage[1] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){200, 300});
    damage[1]->comp_carac = display_comp;
    damage[1]->get_comp = special_comp;
    damage[1]->damage2 = 6.50;
    damage[1]->cost_pc = 2;
    damage[1]->type = my_strdup("damage");
    damage[2] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){100, 400});
    damage[2]->comp_carac = display_comp;
    damage[2]->get_comp = special_comp;
    damage[2]->damage3 = 7.00;
    damage[2]->cost_pc = 3;
    damage[2]->type = my_strdup("damage");
    damage[3] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){200, 500});
    damage[3]->comp_carac = display_comp;
    damage[3]->get_comp = special_comp;
    damage[3]->damage1 = 5.00;
    damage[3]->damage2 = 5.00;
    damage[3]->damage3 = 5.00;
    damage[3]->cost_pc = 4;
    damage[3]->type = my_strdup("damage");
    damage[4] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){100, 600});
    damage[4]->comp_carac = display_comp;
    damage[4]->get_comp = special_comp;
    damage[4]->damage1 = 10.00;
    damage[4]->damage2 = 10.00;
    damage[4]->damage3 = 10.00;
    damage[4]->cost_pc = 5;
    damage[4]->type = my_strdup("damage");
    damage[5] = NULL;
    return damage;
}

comp_t **init_tank_comp(game_t *game)
{
    comp_t **tank = malloc(sizeof(comp_t*) * 6);
    tank[0] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){350, 200});
    tank[0]->comp_carac = display_comp;
    tank[0]->cost_pc = 1;
    tank[0]->type = my_strdup("tank");
    tank[0]->hp = 10;
    tank[0]->get_comp = special_comp;
    tank[1] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){450, 300});
    tank[1]->comp_carac = display_comp;
    tank[1]->cost_pc = 2;
    tank[1]->type = my_strdup("tank");
    tank[1]->shield = 5;
    tank[1]->get_comp = special_comp;
    tank[2] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){350, 400});
    tank[2]->comp_carac = display_comp;
    tank[2]->cost_pc = 3;
    tank[2]->type = my_strdup("tank");
    tank[2]->hp = 20;
    tank[2]->get_comp = special_comp;
    tank[3] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){450, 500});
    tank[3]->comp_carac = display_comp;
    tank[3]->cost_pc = 4;
    tank[3]->hp = 20;
    tank[3]->shield = 5;
    tank[3]->type = my_strdup("tank");
    tank[3]->get_comp = special_comp;
    tank[4] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){350, 600});
    tank[4]->comp_carac = display_comp;
    tank[4]->cost_pc = 5;
    tank[4]->hp = 50;
    tank[4]->shield = 10;
    tank[4]->type = my_strdup("tank");
    tank[4]->get_comp = special_comp;
    tank[5] = NULL;
    return tank;
}

comp_t **init_special_comp(game_t *game)
{
    comp_t **special = malloc(sizeof(comp_t*) * 6);
    special[0] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){600, 200});
    special[0]->comp_carac = display_comp;
    special[0]->cost_pc = 1;
    special[0]->max_stamina = 25;
    special[0]->get_comp = special_comp;
    special[0]->type = my_strdup("special");
    special[1] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){700, 300});
    special[1]->comp_carac = display_comp;
    special[1]->cost_pc = 2;
    special[1]->speed = 0.5;
    special[1]->get_comp = special_comp;
    special[1]->type = my_strdup("special");
    special[2] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){600, 400});
    special[2]->comp_carac = display_comp;
    special[2]->cost_pc = 3;
    special[2]->max_stamina = 25;
    special[2]->get_comp = special_comp;
    special[2]->type = my_strdup("special");
    special[3] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){700, 500});
    special[3]->comp_carac = display_comp;
    special[3]->cost_pc = 4;
    special[3]->invincible_dur = 0.1;
    special[3]->get_comp = special_comp;
    special[3]->type = my_strdup("special");
    special[4] = comp_creat(sfRectangleShape_create(),
    (sfIntRect){0, 0, 50, 50}, (sfVector2f){600, 600});
    special[4]->comp_carac = display_comp;
    special[4]->cost_pc = 5;
    special[4]->invincible_dur = 0.2;
    special[4]->speed = 0.5;
    special[4]->max_stamina = 50;
    special[4]->get_comp = special_comp;
    special[4]->type = my_strdup("special");
    special[5] = NULL;
    return special;
}

void addcomp(game_t *game)
{
    game->comps.damage = init_damage_comp(game);
    game->comps.tank = init_tank_comp(game);
    game->comps.special = init_special_comp(game);
}
