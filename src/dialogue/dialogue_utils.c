/*
** EPITECH PROJECT, 2022
** dialogue_utils.c
** File description:
** dialogue_utils
*/

#include <stdlib.h>
#include "dialogue.h"

char *clean_show_text(char *text)
{
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = ' ';
    return text;
}

char **get_dialogue_text(char *folder, char *file_dialogue)
{
    char *tmp = my_strcat(folder, file_dialogue);
    char *file = get_map(tmp);
    char **text = str_to_array(file, "\n");

    free(tmp);
    free(file);
    return text;
}

int check_empty_text(char *str)
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ')
            return 0;
    }
    return 1;
}
