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
    create_window();
    return 0;
}
