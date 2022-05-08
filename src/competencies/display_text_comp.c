/*
** EPITECH PROJECT, 2022
** display_text_comp.c
** File description:
** display_text_comp
*/

#include "rpg.h"
#include <stdlib.h>

void print_allstat(sfRenderWindow *window, game_t *game, char *nbr)
{
    print_text(window, "Combat Stats", (sfVector2f){900, 100},
    (sfVector2f){1, 1});
    print_text(window, "DAMAGE", (sfVector2f){800, 150}, (sfVector2f){1, 1});
    print_text(window, "frist strike", (sfVector2f){800, 180},
    (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->attack1->damage, nbr),
    (sfVector2f){800, 210}, (sfVector2f){1, 1});
    print_text(window, "second strike", (sfVector2f){800, 240},
    (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->attack2->damage, nbr),
    (sfVector2f){800, 270}, (sfVector2f){1, 1});
    print_text(window, "third strike", (sfVector2f){800, 300},
    (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->attack3->damage, nbr),
    (sfVector2f){800, 330}, (sfVector2f){1, 1});
    print_text(window, "SPEED", (sfVector2f){800, 370}, (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->speed, nbr), (sfVector2f)
    {800, 400}, (sfVector2f){1, 1});
}

void print_moreallstat(sfRenderWindow *window, game_t *game, char *nbr)
{
    print_text(window, "STAMINA", (sfVector2f){800, 440}, (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->max_stamina, nbr),
    (sfVector2f){800, 470}, (sfVector2f){1, 1});
    print_text(window, "HEALTH", (sfVector2f){800, 510}, (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->hp, nbr),
    (sfVector2f){800, 540}, (sfVector2f){1, 1});
    print_text(window, "ARMOR", (sfVector2f){800, 580}, (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->shield, nbr),
    (sfVector2f){800, 610}, (sfVector2f){1, 1});
}

void print_morestat(sfRenderWindow *window, game_t *game, char *nbr,
sfRectangleShape *rect)
{
    print_text(window, my_nbr_to_char(game->player->levl.ptc, nbr),
    (sfVector2f){195, 50}, (sfVector2f){1, 1});
    print_text(window, "level:", (sfVector2f){25, 20}, (sfVector2f){1, 1});
    print_text(window, my_nbr_to_char(game->player->levl.lvl, nbr),
    (sfVector2f){105, 20}, (sfVector2f){1, 1});
    sfRectangleShape_destroy(rect);
    free(nbr);
}


void display_stat(sfRenderWindow *window, game_t *game)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    char *nbr = malloc(sizeof(char) * 9);
    char *nbr2 = malloc(sizeof(char) * 9);

    sfRectangleShape_setPosition(rect, (sfVector2f){750, 100});
    sfRectangleShape_setFillColor(rect, sfBlue);
    sfRectangleShape_setSize(rect, (sfVector2f){500, 600});
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    print_text(window, "SKILL TREE", (sfVector2f){540, 5}, (sfVector2f){1, 1});
    print_allstat(window, game, nbr);
    print_moreallstat(window, game, nbr);
    print_text(window, "XP:", (sfVector2f){25, 650}, (sfVector2f){1, 1});
    print_text(window, my_strcat(my_strcat(
    my_nbr_to_char(game->player->levl.xp, nbr), "/"),
    my_nbr_to_char(game->player->levl.max_xp, nbr2)), (sfVector2f){80, 650},
    (sfVector2f){1, 1});
    print_text(window, "skill points:", (sfVector2f){25, 50},
    (sfVector2f){1, 1});
    print_morestat(window, game, nbr, rect);
}

