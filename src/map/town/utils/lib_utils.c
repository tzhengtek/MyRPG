/*
** EPITECH PROJECT, 2022
** lib_utils.c
** File description:
** lib_utils
*/

#include <stdlib.h>
#include "my.h"

char *my_strcat(char *dest, char *src)
{
    int size_dest = my_strlen(dest);
    int size_src = my_strlen(src);
    char *str = malloc(sizeof(char) * (size_dest + size_src + 1));
    int i = 0;

    if (str == NULL)
        return NULL;
    for (int j = 0; dest[j] != '\0'; j++) {
        str[i] = dest[j];
        i++;
    }
    for (int j = 0; src[j] != '\0'; j++) {
        str[i] = src[j];
        i++;
    }
    str[i] = '\0';
    return str;
}
