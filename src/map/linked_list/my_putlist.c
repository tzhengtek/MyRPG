/*
** EPITECH PROJECT, 2022
** my_putlist.c
** File description:
** my_putlist
*/

#include "my.h"
#include "map.h"

void my_putlist(linked_t *list)
{
    linked_t *tmp = list;

    while (tmp != NULL) {
        my_printf("%d  %d\n", tmp->y, tmp->x);
        tmp = tmp->next;
    }
}
