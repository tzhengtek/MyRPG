/*
** EPITECH PROJECT, 2022
** create_bouttons
** File description:
** create_buttons
*/

#include "rpg.h"
#include <stdlib.h>
#include <stdio.h>
#include "boutons_macro.h"

void init_button_values(button_t *boutton)
{
    sfRectangleShape_setFillColor(boutton->rect, sfRed);
    sfRectangleShape_setScale(boutton->rect, (sfVector2f){1.75, 1.75});
    sfRectangleShape_setPosition(boutton->rect, boutton->pos);
    sfRectangleShape_setSize(boutton->rect,
    (sfVector2f){BIG_BT_WIDTH, BIG_BT_HEIGHT});
    sfRectangleShape_setTextureRect(boutton->rect, boutton->button);
}

button_t *creat_button(sfRectangleShape *rect, sfIntRect btrect,
sfVector2f pos, sfTexture *Texture)
{
    button_t *boutton = malloc(sizeof(button_t));
    boutton->rect = rect;
    boutton->pos = pos;
    boutton->spritesheet = Texture;
    boutton->button = btrect;
    boutton->highlight = btrect;
    boutton->highlight.left += btrect.width;
    boutton->pressed = btrect;
    boutton->pressed.left += btrect.width * 2;
    boutton->is_on = sfFalse;
    // boutton->sound.soundbuf = sfSoundBuffer_createFromFile("");
    // boutton->sound.sound = sfSound_create();
    // sfSound_setBuffer(boutton->sound.sound, boutton->sound.soundbuf);
    sfRectangleShape_setTexture(rect, boutton->spritesheet, 0);
    sfRectangleShape_setOrigin(boutton->rect, (sfVector2f){btrect.width / 2,
    btrect.height / 2});
    init_button_values(boutton);
    return boutton;
}

void addbouton(game_t *game)
{
    // game->bouttons.endbouton = initendboutton();
    game->bouttons.pausebouton = initpauseboutton();
    game->bouttons.setingsbouton = initsettingsboutton();
    game->bouttons.startbouton = initstartboutton();
}

void change_state(button_t *button, sfRenderWindow *window)
{
    sfVector2f mouse_pos = mouse_position(window);

    if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(button->rect)) == sfTrue
    && button->is_on == sfFalse) {
        sfRectangleShape_setTextureRect(button->rect, button->highlight);
    } else if (is_in_square(mouse_pos,
    sfRectangleShape_getGlobalBounds(button->rect)) == sfTrue
    && button->is_on == sfTrue)
        sfRectangleShape_setTextureRect(button->rect, button->pressed);
    else
        sfRectangleShape_setTextureRect(button->rect, button->button);
}

// void sound_button(button_t *button, sfRenderWindow *window)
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
