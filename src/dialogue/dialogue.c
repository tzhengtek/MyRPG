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

static void dialogue_loop
(sfRenderWindow *window, sfEvent *event, dialogue_t *dialogue)
{
    window_event(window, event);
    sfRenderWindow_drawText(window, dialogue->text, NULL);
    sfRenderWindow_display(window);
    sfRenderWindow_clear(window, sfBlack);
}

static void destroy
(dialogue_t *dialogue, char *show_text, sfClock *clock, sfRenderWindow *window)
{
    sfText_destroy(dialogue->text);
    sfFont_destroy(dialogue->font);
    free(show_text);
    free(dialogue);
    sfClock_destroy(clock);
    sfRenderWindow_destroy(window);
}

dialogue_t *create_dialogue(char *av)
{
    dialogue_t *dialogue = malloc(sizeof(dialogue_t));

    dialogue->font = sfFont_createFromFile("font/alagard.ttf");
    dialogue->text = sfText_create();

    int size = my_strlen(av);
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

void create_video_dialogue(char *av)
{
    unsigned int width = WIDTH;
    unsigned int height = HEIGHT;
    sfVideoMode mode = {width, height, 32};
    sfEvent event;
    sfRenderWindow *window =
    sfRenderWindow_create(mode, NAME, sfResize | sfClose, NULL);
    sfRenderWindow_setFramerateLimit(window, FPS);
    sfClock *clock = sfClock_create();
    dialogue_t *dialogue = create_dialogue(av);
    int i = 0;
    char *value = NULL;
    float save = 0;
    while (sfRenderWindow_isOpen(window)) {
        if (get_time_sec(clock) - save > 0.08 && av[i] != '\0') {
            dialogue->show_text[i] = av[i];
            i++;
            save = get_time_sec(clock);
        }
        sfText_setString(dialogue->text, dialogue->show_text);
        sfText_setPosition(dialogue->text, (sfVector2f) {WIDTH / 2, HEIGHT / 2});
        dialogue_loop(window, &event, dialogue);
    }
    destroy(dialogue, dialogue->show_text, clock, window);
}

void show_dialogue(char **av)
{
    create_video_dialogue(av[1]);
}