/*
** EPITECH PROJECT, 2022
** create_dialogue.c
** File description:
** create_dialogue
*/

#include <stdlib.h>
#include "rpg.h"
#include "my.h"
#include "dialogue.h"

dialogue_t *create_dialogue(char **stock_text)
{
    dialogue_t *dialogue = malloc(sizeof(dialogue_t));
    int size = my_strlen(stock_text[0]);

    dialogue->index = 0;
    dialogue->index_text = 1;
    dialogue->time = 0;
    dialogue->font = sfFont_createFromFile("font/alagard.ttf");
    dialogue->text = sfText_create();
    dialogue->origin_text = malloc(sizeof(char) * (size + 1));
    dialogue->origin_text = my_strcpy(dialogue->origin_text, stock_text[0]);
    dialogue->show_text = malloc(sizeof(char) * (size + 1));
    dialogue->show_text[size] = '\0';
    for (int i = 0; i < size; i++)
        dialogue->show_text[i] = ' ';
    sfText_setString(dialogue->text, dialogue->show_text);
    sfText_setPosition(dialogue->text, (sfVector2f) {size * 2, HEIGHT / 2});
    sfText_setColor(dialogue->text, sfWhite);
    sfText_setFont(dialogue->text, dialogue->font);
    return dialogue;
}
