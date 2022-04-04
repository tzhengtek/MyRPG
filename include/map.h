/*
** EPITECH PROJECT, 2021
** my
** File description:
** my
*/

#ifndef MAP_H_

    #define MAP_H_

    #include "rpg.h"

typedef struct map_s {
    int **map;
    char *map_str;
    char **array;
    char ***split;
    int x;
    int y;
    int tmp;
} map_t;

typedef struct tile_s {
    gameobject_t *obj;
    int id;
} tile_t;

char **str_to_array(char *str, char c, char t);
void free_array(char **array);
void get_csv(char *filepath);
void free_all(map_t map);
int open_file(char const *filepath);
int size_maps(char *filepath);
char *get_map(char *filepath);
int nb_line(char **array);
gameobject_t *create_gameobject(void);
void free_gameobject(gameobject_t *obj);

#endif
