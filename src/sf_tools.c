/*
** EPITECH PROJECT, 2022
** tools.c
** File description:
** sf_tools
*/

#include "rpg.h"

sfBool is_in_square(sfVector2f pos, sfFloatRect rect)
{
    if (pos.x > rect.left && pos.x < rect.left + rect.width)
        if (pos.y > rect.top && pos.y < rect.top + rect.height)
            return sfTrue;
    return sfFalse;
}

sfVector2f mouse_position(sfRenderWindow *window, game_t *game)
{
    sfVector2f click_position;
    click_position = sfRenderWindow_mapPixelToCoords(window,
    sfMouse_getPositionRenderWindow(window), game->view);
    return click_position;
}

char *my_nbr_to_char(int nb, char *nbr)
{
    int i = 0;
    for (; nb >= 10; i++) {
        if (nb < 0) {
            nb *= -1;
            nbr[i] = '-';
            i++;
        }
        if (nb >= 10) {
            nbr[i] = nb % 10 + '0';
            nb = nb / 10;
        }
    }
    nbr[i] = nb % 10 + '0';
    nbr[i + 1] = '\0';
    nbr = my_revstr(nbr);
    return nbr;
}

void print_text(sfRenderWindow *window, char *str, sfVector2f pos,
sfVector2f size)
{
    sfText *text;
    sfFont *font;
    font = sfFont_createFromFile("font/alagard.ttf");
    text = sfText_create();
    sfText_setFont(text, font);
    sfText_setPosition(text, pos);
    sfText_setString(text, str);
    sfText_setScale(text, (sfVector2f){size.x, size.y});
    sfRenderWindow_drawText(window, text, NULL);
    sfText_destroy(text);
    sfFont_destroy(font);
}
