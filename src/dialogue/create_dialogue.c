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

void window_event_dialogue
(sfRenderWindow *window, sfEvent *event, dialogue_t *dialogue)
{
    while (sfRenderWindow_pollEvent(window, event)) {
        if (event->key.code == sfKeyEscape)
            sfRenderWindow_close(window);
        if (event->key.code == sfKeyA)
            dialogue->state = 1;
    }
}

char ***get_all_dialogue_text()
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
    dialogue->index_text = 1;
    dialogue->time = 0;
    dialogue->sp_box = sfTexture_createFromFile("maps/dialogue_box.png", NULL);
    dialogue->box = sfRectangleShape_create();
    dialogue->font = sfFont_createFromFile("font/alagard.ttf");
    dialogue->text = sfText_create();
    // dialogue->origin_text = my_strdup(dialogue->stock_text[0][0]);
    // dialogue->show_text = my_strdup(dialogue->origin_text);
    // dialogue->show_text = clean_show_text(dialogue->show_text);
    sfRectangleShape_setTexture(dialogue->box, dialogue->sp_box, sfTrue);
    sfRectangleShape_setSize(dialogue->box, (sfVector2f) {315 * 4, 120});
    dialogue->state = -1;
    sfText_setColor(dialogue->text, sfWhite);
    sfText_setFont(dialogue->text, dialogue->font);
    return dialogue;
}
