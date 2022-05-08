/*
** EPITECH PROJECT, 2022
** create_pnj.c
** File description:
** createè_pnj
*/

#include <stdlib.h>
#include "map.h"
#include "macro_layer.h"

static linked_t *check_pos_pnj(int **map_town, int i, int j, linked_t *list)
{
    if (map_town[i][j] == -1)
        list = add_at_pos(list, j, i, 0);
    return list;
}

static void put_random_pos_pnj(linked_t *list, game_map_t *game)
{
    linked_t *tmp = list;
    linked_t *tmp2 = list;
    int size = my_list_size(list);
    int random = 0;

    game->pnj = malloc(sizeof(pnj_t) * 2);
    random = rand() % size;
    for (int i = 0; i < random; i++)
        tmp = tmp->next;
    game->pnj[0] = create_pnj(game, PNJ1, (sfVector2f)
    {(float)tmp->x * SIZE, (float)tmp->y * SIZE}, 1);
    random = rand() % size;
    for (int i = 0; i < random; i++)
        tmp2 = tmp2->next;
    game->pnj[1] = create_pnj(game, PNJ2, (sfVector2f)
    {(float)tmp2->x * SIZE, (float)tmp2->y * SIZE}, 2);
}

void put_pnj_in_map(int **map_town, game_map_t *game)
{
    linked_t *list = NULL;

    for (int i = 0; map_town[i] != NULL; i++) {
        for (int j = 0; map_town[i][j] != END_INT; j++)
            list = check_pos_pnj(map_town, i, j, list);
    }
    put_random_pos_pnj(list, game);
    my_freelist(list);
}
