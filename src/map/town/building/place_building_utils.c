/*
** EPITECH PROJECT, 2022
** place_building_utils.c
** File description:
** place_building_utils
*/

#include <stdlib.h>
#include "macro_layer.h"

static int condition_check_road(int *bg)
{
    for (int i = 0; bg[i] != END_INT; i++) {
        if (bg[i] == DIRT)
            return 1;
    }
    return 0;
}

int check_all_road(int **bg)
{
    for (int i = 0; bg[i] != NULL; i++) {
        if (condition_check_road(bg[i]) == 1)
            return 1;
    }
    return 0;
}
