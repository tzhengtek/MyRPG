/*
** EPITECH PROJECT, 2022
** create_dialogue.c
** File description:
** create_dialogue
*/

#include <stdlib.h>
#include <dirent.h>
#include "rpg.h"
#include "my.h"
#include "dialogue.h"

static char ***get_all_dialogue_text()
{
    char folder[4] = "txt";
    DIR *d = opendir(folder);
    struct dirent *pDirent;
    char ***text = malloc(sizeof(char **) * (nb_content_folder(folder) + 1));
    char *save = my_strcat(folder, "/");
    int index = 0;

    text[nb_content_folder(folder)] = NULL;
    while ((pDirent = readdir(d)) != NULL) {
        if (check_is_asset_file(pDirent->d_name) == 1) {
            text[index] = get_dialogue_text(save, pDirent->d_name);
            index++;
        }
    }
    free(save);
    closedir(d);
    return text;
}

dialogue_t *create_dialogue()
{
    dialogue_t *dialogue = malloc(sizeof(dialogue_t));

    dialogue->stock_text = get_all_dialogue_text();
    dialogue->index = 0;
    dialogue->kill = 0;
    dialogue->quest = 0;
    dialogue->index_text = 1;
    dialogue->time = 0;
    dialogue->state = -1;
    dialogue->sp_box = sfTexture_createFromFile("maps/dialogue_box.png", NULL);
    dialogue->box = sfRectangleShape_create();
    dialogue->font = sfFont_createFromFile("font/alagard.ttf");
    dialogue->text = sfText_create();
    dialogue->origin_text = malloc(sizeof(char));
    dialogue->show_text = malloc(sizeof(char));
    sfRectangleShape_setTexture(dialogue->box, dialogue->sp_box, sfTrue);
    sfRectangleShape_setSize(dialogue->box, (sfVector2f) {315 * 4, 120});
    sfText_setColor(dialogue->text, sfWhite);
    sfText_setFont(dialogue->text, dialogue->font);
    return dialogue;
}
