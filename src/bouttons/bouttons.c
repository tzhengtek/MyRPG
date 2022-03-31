/*
** EPITECH PROJECT, 2022
** bouttons.c
** File description:
** bouttons
*/

#include "rpg.h"
#include <stdlib.h>

// void change_color_pressed
// (button_t *button , sfRenderWindow *window, sfEvent event)
// {
//     sfVector2f pos = sfRectangleShape_getPosition(button->rect);
//     sfVector2f size = sfRectangleShape_getSize(button->rect);
//     sfVector2i mouse = sfMouse_getPositionRenderWindow(window);

//     if (mouse.x > pos.x &&
//         mouse.x < pos.x + size.x &&
//         mouse.y > pos.y &&
//         mouse.y < pos.y + size.y) {
//         sfRectangleShape_setTextureRect(button->rect, button->pressed);
//     }
//     else
//         sfRectangleShape_setTextureRect(button->rect, button->button);
// }

// void update_button(button_t *button, sfRenderWindow *window)
// {
//     sfVector2i mouse = sfMouse_getPositionRenderWindow(window);
//     sfVector2f pos = sfRectangleShape_getPosition(button->rect);
//     sfVector2f size = sfRectangleShape_getSize(button->rect);

//     if (mouse.x > pos.x && mouse.x < pos.x + size.x &&
//         mouse.y > pos.y && mouse.y < pos.y + size.y) {
//         if (sfMouse_isButtonPressed(sfMouseLeft) == sfFalse)
//             sfRectangleShape_setTextureRect(button->rect, button->highlight);
//         if (button->is_on == sfFalse) {
//             button->is_on = sfTrue;
//             sfSound_stop(button->sound->sound);
//             sfSound_play(button->sound->sound);
//         }
//     } else {
//         sfRectangleShape_setTextureRect(button->rect, button->button);
//         button->is_on = sfFalse;
//     }
// }

sfBool is_in_square(sfVector2f pos, sfFloatRect rect)
{
    if (pos.x > rect.left && pos.x < rect.left + rect.width)
        if (pos.y > rect.top && pos.y < rect.top + rect.height)
            return sfTrue;
    return sfFalse;
}

button_t *creat_button(sfRectangleShape *rect, sfIntRect btrect,
 sfVector2f pos)//, sfTexture *Texture)
{
    button_t *boutton = malloc(sizeof(button_t));
    boutton->rect = rect;
    boutton->pos = pos;
    //boutton->spritesheet = Texture;
    boutton->button = btrect;
    boutton->highlight = btrect;
    boutton->highlight.left += btrect.width;
    boutton->pressed = btrect;
    boutton->pressed.left += btrect.width * 2;
    boutton->is_on = sfFalse;
    // boutton->sound.soundbuf = sfSoundBuffer_createFromFile("");
    // boutton->sound.sound = sfSound_create();
    // sfSound_setBuffer(boutton->sound.sound, boutton->sound.soundbuf);
    //sfRectangleShape_setTexture(rect, Texture, 0);
    sfRectangleShape_setFillColor(boutton->rect, sfRed);
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
    sfRectangleShape_setSize(boutton->rect, (sfVector2f){40, 40});
    //sfRectangleShape_setTextureRect(boutton->rect, boutton->button);
    sfRectangleShape_setOrigin(boutton->rect, (sfVector2f){btrect.width / 2,
    btrect.height / 2});
    printf("here\n");
    return boutton;
}

button_t **initstartboutton(void)
{
    button_t **menu = malloc(sizeof(button_t*) * 3);
    menu[0] = creat_button(sfRectangleShape_create(), (sfIntRect){0, 0, 30, 30}, (sfVector2f){300, 300});
    //menu[1] = creat_button();
    //menu[2] = creat_button();
    return menu;
}

void addbouton(game_t *game)
{
    // game->bouttons.competbouton = initcompboutton();
    // game->bouttons.endbouton = initendboutton();
    // game->bouttons.gamebouton = initgameboutton();
    // game->bouttons.pausebouton = initpauseboutton();
    // game->bouttons.setingsbouton = initsettingsboutton();
    game->bouttons.startbouton = initstartboutton();
}
