/*
** EPITECH PROJECT, 2022
** my_arrdup.c
** File description:
** my_arrdup
*/

#include <stdlib.h>
#include "my.h"
#include "map.h"

char **my_arrdup(char **src)
{
    char **dest = malloc(sizeof(char *) * (nb_line(src) + 1));

    if (dest == NULL)
        return NULL;
    dest[nb_line(src)] = NULL;
    for (int i = 0; src[i] != NULL; i++)
        dest[i] = malloc(sizeof(char) * (my_strlen(src[i]) + 1));
    for (int i = 0; src[i] != NULL; i++)
        my_strcpy(dest[i], src[i]);
    return dest;
}

int nb_line_int(int **array)
{
    int i = 0;

    for (; array[i] != NULL; i++);
    return i;
}

int my_strlen_int(int *str, int limit)
{
    int i = 0;

    for (; str[i] != limit; i++);
    return i;
}

int **my_arrdup_int(int **src, int limit)
{
    int j = 0;
    int index_end = nb_line_int(src);
    int **dest = malloc(sizeof(int *) * (index_end + 1));

    if (dest == NULL)
        return NULL;
    dest[index_end] = NULL;
    for (int i = 0; src[i] != NULL; i++)
        dest[i] = malloc(sizeof(int) * (my_strlen_int(src[i], limit) + 1));
    for (int i = 0; src[i] != NULL; i++) {
        for (j = 0; src[i][j] != limit; j++)
            dest[i][j] = src[i][j];
        dest[i][j] = limit;
    }
    return dest;
}
