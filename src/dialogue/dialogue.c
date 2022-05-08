/*
** EPITECH PROJECT, 2022
** dialogue.c
** File description:
** dialogue
*/

#include <stdlib.h>
#include "map.h"
#include "my.h"
#include "dialogue.h"

void destroy_dialogue(dialogue_t *dialogue)
{
    for (int i = 0; dialogue->stock_text[i] != NULL; i++)
        free_array(dialogue->stock_text[i]);
    free(dialogue->stock_text);
    sfRectangleShape_destroy(dialogue->box);
    sfTexture_destroy(dialogue->sp_box);
    sfText_destroy(dialogue->text);
    sfFont_destroy(dialogue->font);
    // free(dialogue->show_text);
    // free(dialogue->origin_text);
    free(dialogue);
}
