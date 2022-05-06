/*
** EPITECH PROJECT, 2022
** main.c
** File description:
** main
*/

#include <dirent.h>
#include <stdlib.h>
#include <stdint.h>
#include "my.h"
#include "rpg.h"
#include "macro_layer.h"
#include "dialogue.h"
#include "map.h"

int main(int ac, char **av, char **env)
{
    (void) ac;
    (void) av;
    if (env[0] == NULL) {
        my_printf("can't run csfml without env\n");
        return 84;
    }
    // game_map_t *game_map = generate_map();
    // sfTexture_destroy(game_map->sp);
    // free_object(game_map->obj);
    // for (int i = 0; i < SIZE_MAP_Y; i++)
    //     free(game_map->colision[i]);
    // free(game_map->colision);
    // free(game_map);
    //show_dialogue(av[1]);
    //get_map_from_csv(av[1]);
    create_window();
    return 0;
}
