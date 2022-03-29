/*
** EPITECH PROJECT, 2021
** my
** File description:
** my
*/

#ifndef MAP_H_

    #define MAP_H_

    #include <stdio.h>
    #include <stdlib.h>
    #include <fcntl.h>
    #include <unistd.h>

char **str_to_array(char *str, char c, char t);
void free_array(char **array);
void get_csv(char *filepath);
void free_all(char ***split, char **array, char *map_str, int **map);
int open_file(char const *filepath);
int size_maps(char *filepath);
char *get_map(char *filepath);
int nb_line(char **array);

#endif
