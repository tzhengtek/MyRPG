/*
** EPITECH PROJECT, 2022
** dialogue_text.c
** File description:
** dialogue_text
*/

#include <stdlib.h>
#include "rpg.h"
#include "dialogue.h"
#include "my.h"

static void set_position_text(dialogue_t *dialogue)
{
    sfFloatRect rec;
    sfVector2f pos_rec;
    sfVector2f pos;

    sfText_setString(dialogue->text, dialogue->show_text);
    rec = sfText_getGlobalBounds(dialogue->text);
    pos_rec = (sfVector2f) {rec.width / 2, rec.height / 2};
    sfText_setOrigin(dialogue->text, pos_rec);
    pos = (sfVector2f) {WIDTH / 2, HEIGHT - HEIGHT / 4};
    sfText_setPosition(dialogue->text, pos);
}

static void add_letter(sfClock *clock, dialogue_t *dialogue)
{
    int size = my_strlen(dialogue->origin_text);
    int cond1 = get_time_sec(clock) - dialogue->time > (1.0 / size);
    int cond2 = dialogue->origin_text[dialogue->index] != '\0';

    if (cond1 && cond2) {
        dialogue->show_text[dialogue->index] =
                                        dialogue->origin_text[dialogue->index];
        dialogue->index++;
        dialogue->time = get_time_sec(clock);
    }
}

static void get_next_text(dialogue_t *dialogue, char **stock_text)
{
    free(dialogue->origin_text);
    free(dialogue->show_text);
    dialogue->origin_text = my_strdup(stock_text[dialogue->index_text]);
    dialogue->show_text = my_strdup(stock_text[dialogue->index_text]);
    clean_show_text(dialogue->show_text);
    dialogue->index = 0;
    dialogue->index_text++;
}

static void check_next_text
(sfClock *clock, dialogue_t *dialogue, char **stock_text)
{
    int cond1 = my_strcmp(dialogue->origin_text, dialogue->show_text) == 0;
    int cond2 = get_time_sec(clock) - dialogue->time > 1.0;
    if (cond1 && cond2) {
        if (stock_text[dialogue->index_text] != NULL)
            get_next_text(dialogue, stock_text);
        else
            clean_show_text(dialogue->show_text);
    }
}

void update_dialogue(dialogue_t *dialogue, sfClock *clock, char **stock_text)
{
    add_letter(clock, dialogue);
    set_position_text(dialogue);
    check_next_text(clock, dialogue, stock_text);
}
