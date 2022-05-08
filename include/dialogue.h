/*
** EPITECH PROJECT, 2022
** dialogue.h
** File description:
** dialogue
*/

#ifndef DIALOGUE_H_
    #define DIALOGUE_H_

    #include <SFML/Graphics.h>

typedef struct dialogue_s {
    sfFont *font;
    sfText *text;
    char *origin_text;
    char *show_text;
    int index;
    float time;
    int index_text;
} dialogue_t;

void show_dialogue(char *file_dialogue);
float get_time_sec(sfClock *clock);
void update_dialogue(dialogue_t *dialogue, sfClock *clock, char **stock_text);
char *my_strcat(char *dest, char *src);
char *get_map(char *filepath);
char **get_dialogue_text(char *file_dialogue);
char *clean_show_text(char *text);
dialogue_t *create_dialogue(char **stock_text);
char **str_to_array(char *str, char *separator);

#endif /* !DIALOGUE_H_ */
