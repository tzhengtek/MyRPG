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

static void destroy_dialogue
(dialogue_t *dialogue, sfClock *clock, sfRenderWindow *window)
{
    sfText_destroy(dialogue->text);
    sfFont_destroy(dialogue->font);
    free(dialogue->show_text);
    free(dialogue->origin_text);
    free(dialogue);
    sfClock_destroy(clock);
    sfRenderWindow_destroy(window);
}

sfRenderWindow *create_dialogue_window(void)
{
    unsigned int width = WIDTH;
    unsigned int height = HEIGHT;
    sfVideoMode mode = {width, height, 32};
    sfRenderWindow *window =
    sfRenderWindow_create(mode, NAME, sfResize | sfClose, NULL);
    sfRenderWindow_setFramerateLimit(window, FPS);
    return window;
}

void create_video_dialogue(char *file_dialogue)
{
    sfRenderWindow *window = create_dialogue_window();
    sfEvent event;
    sfClock *clock = sfClock_create();
    char **stock_text = get_dialogue_text(file_dialogue);
    dialogue_t *dialogue = create_dialogue(stock_text);

    while (sfRenderWindow_isOpen(window)) {
        update_dialogue(dialogue, clock, stock_text);
        dialogue_loop(window, &event, dialogue);
    }
    free_array(stock_text);
    destroy_dialogue(dialogue, clock, window);
}

void show_dialogue(char *file_dialogue)
{
    create_video_dialogue(file_dialogue);
}