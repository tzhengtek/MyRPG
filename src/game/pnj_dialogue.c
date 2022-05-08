/*
** EPITECH PROJECT, 2022
** pnj_dialogue.c
** File description:
** pnj_dialogue
*/

#include <stdlib.h>
#include "macro_layer.h"
#include "map.h"
#include "my.h"

int update_dialogue
(dialogue_t *dialogue, sfClock *clock, char **stock_text, sfView *view)
{
    add_letter(clock, dialogue);
    set_position_text(dialogue, view);
    return check_next_text(clock, dialogue, stock_text);
}

static void condition_check_interaction(int j, game_t *game, pnj_t pnj)
{
    int cond1 = is_coll_rect_circ(game->player->hitbox, pnj.range) == sfTrue;
    int cond2 = game->inputs[j].action == interact;
    int cond3 = game->inputs[j].pressed == sfTrue;

    if (cond1 && cond2 && cond3) {
        game->dialogue->state = pnj.state;
        game->dialogue->origin_text =
            my_strdup(game->dialogue->stock_text[game->dialogue->state][0]);
        game->dialogue->show_text = my_strdup(game->dialogue->origin_text);
    }
}

static void check_interaction_pnj
(sfRenderWindow *window, game_t *game, pnj_t *pnj)
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; game->inputs[j].action != null; j++)
            condition_check_interaction(j, game, pnj[i]);
        sfRenderWindow_drawRectangleShape(window, pnj[i].obj->rect, NULL);
    }
}

void end_of_dialogue(game_t *game)
{
    if (update_dialogue(game->dialogue, game->clock,
        game->dialogue->stock_text[game->dialogue->state], game->view) == 0) {
        game->dialogue->state = -1;
        game->dialogue->index_text = 1;
        game->dialogue->index = 0;
        game->dialogue->show_text = clean_show_text(game->dialogue->show_text);
    }
}

void display_dialogue
(sfRenderWindow *window, game_map_t *game_map, game_t *game)
{
    pnj_t *pnj = create_all_pnj(2, game_map);
    sfVector2f pos;
    sfVector2f view = sfView_getCenter(game->view);

    check_interaction_pnj(window, game, pnj);
    if (game->dialogue->state != -1) {
        pos = (sfVector2f) {view.x - (WIDTH / 2), view.y + (HEIGHT / 2) - 120};
        sfRectangleShape_setPosition(game->dialogue->box, pos);
        sfRenderWindow_drawRectangleShape(window, game->dialogue->box, NULL);
        end_of_dialogue(game);
        sfText_setString(game->dialogue->text, game->dialogue->show_text);
    }
    sfRenderWindow_drawText(window, game->dialogue->text, NULL);
    for (int i = 0; i < 2; i++) {
        sfRectangleShape_destroy(pnj[i].obj->rect);
        free(pnj[i].obj);
    }
    free(pnj);
}
