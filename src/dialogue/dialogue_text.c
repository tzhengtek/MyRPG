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
#include "macro_layer.h"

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

static void set_position_text(dialogue_t *dialogue, sfView *view)
{
    sfFloatRect rec;
    sfVector2f pos_rec;
    sfVector2f pos;
    sfVector2f view_pos = sfView_getCenter(view);

    rec = sfText_getGlobalBounds(dialogue->text);
    pos_rec = (sfVector2f) {rec.width / 2, rec.height / 2};
    sfText_setOrigin(dialogue->text, pos_rec);
    pos = (sfVector2f) {view_pos.x, view_pos.y + (HEIGHT / 2) - POS_TEXT};
    sfText_setPosition(dialogue->text, pos);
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

int update_dialogue
(dialogue_t *dialogue, sfClock *clock, char **stock_text, sfView *view)
{
    add_letter(clock, dialogue);
    set_position_text(dialogue, view);
    return check_next_text(clock, dialogue, stock_text);
}

int check_next_text
(sfClock *clock, dialogue_t *dialogue, char **stock_text)
{
    int cond1 = my_strcmp(dialogue->origin_text, dialogue->show_text) == 0;
    int cond2 = get_time_sec(clock) - dialogue->time > 1.0;
    if (cond1 && cond2) {
        if (stock_text[dialogue->index_text] != NULL)
            get_next_text(dialogue, stock_text);
        else {
            clean_show_text(dialogue->show_text);
            return 0;
        }
    }
    return 1;
}
