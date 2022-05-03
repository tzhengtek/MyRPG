/*
** EPITECH PROJECT, 2022
** inv bouttons
** File description:
** inv_bouttons
*/


#include "rpg.h"
#include <stdlib.h>
#include <stdio.h>

button_t **initinvboutton(void)
{
    button_t **menu = malloc(sizeof(button_t*) * 4);
    menu[0] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){100, 50});
    menu[1] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 100});
    menu[2] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 150});
    menu[3] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 200});
    menu[4] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 250});
    menu[5] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 300});
    menu[6] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 350});
    menu[7] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 400});
    menu[8] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 450});
    menu[9] = creat_button(sfRectangleShape_create(),
    (sfIntRect){0, 0, 30, 30}, (sfVector2f){250, 500});
    menu[10] = NULL;
    return menu;
}
