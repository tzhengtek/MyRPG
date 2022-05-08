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
    char ***stock_text;
    sfTexture *sp_box;
    sfText *text;
    sfRectangleShape *box;
    char *origin_text;
    char *show_text;
    int index;
    float time;
    int index_text;
    int state;
    int min;
    int max;
    int quest;
} dialogue_t;

void show_dialogue(char *file_dialogue);
float get_time_sec(sfClock *clock);
// void update_dialogue
// (dialogue_t *dialogue, sfClock *clock, char **stock_text, gameobject_t *pnj);
char *my_strcat(char *dest, char *src);
char *get_map(char *filepath);
char **get_dialogue_text(char *folder, char *file_dialogue);
char *clean_show_text(char *text);
dialogue_t *create_dialogue(void);
char **str_to_array(char *str, char *separator);
int check_empty_text(char *str);
void window_event_dialogue
(sfRenderWindow *window, sfEvent *event, dialogue_t *dialogue);
int nb_content_folder(char *folder);
int check_is_asset_file(char *file);
void destroy_dialogue(dialogue_t *dialogue);
int check_next_text
(sfClock *clock, dialogue_t *dialogue, char **stock_text);
int update_dialogue
(dialogue_t *dialogue, sfClock *clock, char **stock_text, sfView *view);

#endif /* !DIALOGUE_H_ */
