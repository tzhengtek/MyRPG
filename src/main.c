/*
** EPITECH PROJECT, 2022
** main.c
** File description:
** main
*/

#include "my.h"
#include "rpg.h"
#include <stdlib.h>

int main(int ac, char **av, char **env)
{
    (void) ac;
    (void) av;
    if (env[0] == NULL) {
        my_printf("can't run csfml without env\n");
        return 84;
    }
    get_csv(av[1]);
    // create_window();
    return 0;
}
