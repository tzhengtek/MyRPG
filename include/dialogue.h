/*
** EPITECH PROJECT, 2022
** dialogue.h
** File description:
** dialogue
*/

#ifndef DIALOGUE_H_
    #define DIALOGUE_H_

typedef struct dialogue_s {
    sfFont *font;
    sfText *text;
    char *origin_text;
    char *show_text;
} dialogue_t;

void show_dialogue(char **av);
float get_time_sec(sfClock *clock);

#endif /* !DIALOGUE_H_ */
