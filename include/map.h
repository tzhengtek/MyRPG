/*
** EPITECH PROJECT, 2021
** my
** File description:
** my
*/

#ifndef MAP_H_

    #define MAP_H_

    #include "rpg.h"
    #define SIZE 32
    #define LIMIT_SP 15

typedef struct vector_s {
    int x;
    int y;
} vector_t;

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

char **str_to_array(char *str, char *separator);
void free_array(char **array);
void get_csv(char *filepath);
void free_all(map_t map, tile_t **obj, sfTexture *sp);
int open_file(char const *filepath);
int size_maps(char *filepath);
char *get_map(char *filepath);
int nb_line(char **array);
gameobject_t *create_gameobject(void);
void free_gameobject(gameobject_t *obj);
map_t create_map(void);
char ***return_big_map(char **array);
int **create_map_int(char ***split);
void get_rect_from_spritesheet(tile_t **obj, map_t *map, sfTexture *sp);
tile_t **create_all_object(map_t *map, sfTexture *sp);
sfVector2f create_vec(float size1, float size2);
sfIntRect create_rect(int top, int left, int width, int height);
int count_nb_object(int **map);
int count_obj(int *map, int count);

int start_map(void);

#endif
