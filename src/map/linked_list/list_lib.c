/*
** EPITECH PROJECT, 2022
** lib_list.c
** File description:
** lib_list
*/

#include <stdlib.h>
#include "map.h"

int my_list_size(linked_t const *begin)
{
    linked_t const *tmp;
    int counter = 0;

    tmp = begin;
    while (tmp != NULL) {
        tmp = tmp->next;
        counter++;
    }
    return counter;
}

linked_t *create_data(int x, int y)
{
    linked_t *list = malloc(sizeof(linked_t));

    if (list == NULL)
        return NULL;
    list->x = x;
    list->y = y;
    list->next = NULL;
    return list;
}

linked_t *my_free_list_pos(linked_t *list, int pos)
{
    linked_t *current = list;
    linked_t *precedent = list;
    int i = 0;

    if (my_list_size(list) == 0)
        return list;
    if (pos > my_list_size(list))
        return list;
    if (pos == 0) {
        list = list->next;
        free(current);
        return list;
    }
    for (; i < pos; i++) {
        precedent = current;
        current = current->next;
    }
    precedent->next = current->next;
    free(current);
    return list;
}

linked_t *add_at_pos(linked_t *list, int x, int y, int pos)
{
    linked_t *current = list;
    linked_t *precedent = list;
    linked_t *cell = create_data(x, y);
    int i = 0;

    if (my_list_size(list) == 0)
        return cell;
    if (pos > my_list_size(list))
        return list;
    if (pos == 0) {
        cell->next = list;
        return cell;
    }
    for (; i < pos; i++) {
        precedent = current;
        current = current->next;
    }
    precedent->next = cell;
    cell->next = current;
    return list;
}

void my_freelist(linked_t *list)
{
    linked_t *tmp = NULL;

    while (list != NULL) {
        tmp = list->next;
        free(list);
        list = tmp;
    }
}
