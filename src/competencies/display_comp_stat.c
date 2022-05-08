/*
** EPITECH PROJECT, 2022
** display_comp_stat.c
** File description:
** display_comp_stat
*/

#include "rpg.h"
#include <stdlib.h>

sfVector2f print_stat_comp(comp_t *comp, sfRenderWindow *window,
game_t *game, sfVector2f txt_pos)
{
    char *nbr = malloc(sizeof(char) * 9);

    if (comp->speed != 0) {
        txt_pos.y += 20;
        print_text(window, my_strcat("speed: +", my_nbr_to_char(comp->speed,
        nbr)), txt_pos, (sfVector2f){0.75, 0.75});
    }
    if (comp->max_stamina != 0) {
        txt_pos.y += 20;
        print_text(window, my_strcat("max_stamina: +",
        my_nbr_to_char(comp->max_stamina, nbr)), txt_pos,
        (sfVector2f){0.75, 0.75});
    }
    free(nbr);
    return txt_pos;
}

sfVector2f print_comp_stat_all(comp_t *comp, sfRenderWindow *window,
game_t *game, sfVector2f txt_pos)
{
    char *nbr = malloc(sizeof(char) * 9);

    txt_pos.x += 30;
    print_text(window, "Cost:", txt_pos, (sfVector2f){0.75, 0.75});
    txt_pos.x += 60;
    print_text(window, my_nbr_to_char(comp->cost_pc, nbr), txt_pos,
    (sfVector2f){0.75, 0.75});
    txt_pos.x -= 50;
    txt_pos.y += 20;
    print_text(window, "Stat Bonus", txt_pos, (sfVector2f){0.75, 0.75});
    txt_pos = print_stat_comp(comp, window, game, txt_pos);
    free(nbr);
    return txt_pos;
}

sfVector2f print_comp_stat_dmg(comp_t *comp, sfRenderWindow *window,
game_t *game, sfVector2f txt_pos)
{
    char *nbr = malloc(sizeof(char) * 9);

    if (comp->damage3 != 0) {
        txt_pos.y += 20;
        print_text(window, my_strcat("third strike: +",
        my_nbr_to_char(comp->damage3, nbr)), txt_pos,
        (sfVector2f){0.75, 0.75});
    }
    free(nbr);
    return txt_pos;
}

sfVector2f print_comp_stat_bis(comp_t *comp, sfRenderWindow *window,
game_t *game, sfVector2f txt_pos)
{
    char *nbr = malloc(sizeof(char) * 9);

    if (comp->damage1 != 0) {
        txt_pos.y += 20;
        print_text(window, my_strcat("frist strike: +",
        my_nbr_to_char(comp->damage1, nbr)), txt_pos,
        (sfVector2f){0.75, 0.75});
    }
    if (comp->damage2 != 0) {
        txt_pos.y += 20;
        print_text(window, my_strcat("second strike: +",
        my_nbr_to_char(comp->damage2, nbr)), txt_pos,
        (sfVector2f){0.75, 0.75});
    }
    txt_pos = print_comp_stat_dmg(comp, window, game, txt_pos);
    free(nbr);
    return txt_pos;
}

void print_comp_stat(comp_t *comp, sfRenderWindow *window,
game_t *game)
{
    char *nbr = malloc(sizeof(char) * 9);
    sfVector2f txt_pos = comp->pos;

    txt_pos = print_comp_stat_all(comp, window, game, txt_pos);
    txt_pos = print_comp_stat_bis(comp, window, game, txt_pos);
    if (comp->hp != 0) {
        txt_pos.y += 20;
        print_text(window, my_strcat("health: +",
        my_nbr_to_char(comp->hp, nbr)), txt_pos, (sfVector2f){0.75, 0.75});
    }
    if (comp->shield != 0) {
        txt_pos.y += 20;
        print_text(window, my_strcat("armor: +",
        my_nbr_to_char(comp->shield, nbr)), txt_pos, (sfVector2f){0.75, 0.75});
    }
    free(nbr);
}
