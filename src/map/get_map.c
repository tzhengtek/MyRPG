/*
** EPITECH PROJECT, 2022
** get_map.c
** File description:
** get_map
*/

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include "map.h"
#include "my.h"

int open_file(char const *filepath)
{
    int fd = 0;
    fd = open(filepath, O_RDONLY);
    return fd;
}

int size_maps(char *filepath)
{
    size_t size = 0;
    char *line = NULL;
    FILE *file = fopen(filepath, "r");
    int len = 0;
    int count = 0;
    int height = 0;

    if (file == NULL)
        return -1;
    len = getline(&line, &size, file);
    while (len != -1) {
        count += my_strlen(line);
        len = getline(&line, &size, file);
        height++;
    }
    fclose(file);
    free(line);
    return count;
}
int size_maps(char *filepath)
{
    size_t size = 0;
    char *line = NULL;
    int fd = open(filepath, O_RDWR);
    int len = 0;
    int count = 0;
    int height = 0;

    if (fd == -1)
        return -1;
    len = getline(&line, &size, fd);
    while (len != -1) {
        count += my_strlen(line);
        len = getline(&line, &size, fd);
        height++;
    }
    fclose(file);
    free(line);
    return count;
}

char *get_map(char *filepath)
{
    int nb = 0;
    char *map = NULL;
    int show = 0;
    int file = 0;

    if ((file = open_file(filepath)) == -1)
        return NULL;
    nb = size_maps(filepath);
    map = malloc(sizeof(char) * (nb + 1));
    if (map == NULL)
        return NULL;
    show = read(file, map, nb);
    if (show == -1)
        return NULL;
    map[show] = '\0';
    close(file);
    return map;
}

int nb_line(char **array)
{
    int i = 0;

    for (; array[i] != NULL; i++);
    return i;
}
