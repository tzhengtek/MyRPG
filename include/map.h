/*
** EPITECH PROJECT, 2021
** my
** File description:
** my
*/

#ifndef MAP_H_

    #define MAP_H_

    #include <stdbool.h>
    #include "rpg.h"

typedef enum direction_e {
    dir_up,
    dir_down,
    dir_left,
    dir_right,
} direction_t;

typedef struct count_s {
    int *list;
    int index;
} count_t;

typedef struct layer_s {
    int **map_town;
    int **colision;
    int **map;
    int **town;
    int **bg;
    int **final_map;
    int **final_town;
    sfTexture *sp;
} layer_t;

typedef struct vector_s {
    int x;
    int y;
} vector_t;

typedef struct building_s {
    int ***building;
    int nb;
    vector_t *size;
} building_t;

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

typedef struct final_map_s {
    int **colision;
    int **map;
    int **map_town;
} final_map_t;

typedef struct game_map_s {
    tile_t ***obj;
    bool **final_colision;
    bool **colision;
    pnj_t *pnj;
    sfTexture *sp;
} game_map_t;

typedef struct linked_s {
    int x;
    int y;
    struct linked_s *next;
} linked_t;

char **str_to_array(char *str, char *separator);
void free_array(char **array);
map_t *get_csv(char *filepath);
void free_all(map_t *map, tile_t **obj, sfTexture *sp);
int open_file(char const *filepath);
int size_maps(char *filepath);
char *get_map(char *filepath);
int nb_line(char **array);
gameobject_t *create_gameobject(void);
void free_gameobject(gameobject_t *obj);
char ***return_big_map(char **array);
int **create_map_int(char ***split);
void get_rect_from_spritesheet(tile_t **obj, map_t *map, sfTexture *sp);
tile_t **create_all_object(map_t *map, sfTexture *sp);
sfVector2f create_vec(void);
sfIntRect create_rect(int top, int left, int width, int height);
int count_nb_object(int **map);
int count_obj(int *map, int count);

layer_t *generate_town(int line, int cols);
map_t *create_map(void);
int get_map_from_csv(char *filepath);
void free_stock_map(map_t *map);
int **my_arrdup_int(int **src, int limit);
char **my_arrdup(char **src);
building_t *create_building(char *type_building);
int check_is_asset_file(char *file);

char *my_strcat(char *dest, char *src);

linked_t *create_data(int x, int y);
linked_t *my_free_list_pos(linked_t *list, int pos);
linked_t *add_at_pos(linked_t *list, int x, int y, int pos);
void my_freelist(linked_t *list);
void my_putlist(linked_t *list);
int my_list_size(linked_t const *begin);

void create_video_better_than_mathieu(tile_t ***obj);

sfVector2i *get_center_town(int line, int cols);

void free_building(building_t *building);
void free_town
(sfVector2i *center, building_t **stock, sfVector2i **list);
void free_object(tile_t ***obj);

int **create_int_array(int x, int y, int content, int limit);
void my_putarr_int(int **array, int limit);
int check_is_asset_file(char *file);
void put_array_in_array(int **dest, int **src, sfVector2i pos, int limit);
int get_random_line(void);

// int random_building(building_t **stock, int **town, int *select);
// sfVector2i *random_building
// (building_t **stock, layer_t *layer, sfVector2i **center, int *select);
void put_border_building(sfVector2i pos, sfVector2i size, int **town);

int my_intlen(int *str, int limit);
int nb_line_int(int **array);

void put_center_background
(int *select, int **bg, sfVector2i *pos, building_t **stock);
int **get_background(int **src, int limit, int id_sprite);
void put_building_background
(int **bg, int **building, sfVector2i pos, int limit);

void put_border_building(sfVector2i pos, sfVector2i size, int **town);
linked_t *get_all_building_possible(building_t **stock);

void create_path_to_center
(int **building, sfVector2i **center_pos, sfVector2i pos, int **bg);

void put_border_building(sfVector2i pos, sfVector2i size, int **town);

linked_t *check_random_pos_building
(int **town, sfVector2i pos, sfVector2i size, linked_t *list);

// create_utils.c
layer_t *create_layer(int cols, int line);
sfVector2i *create_vector(int x, int y);
building_t **create_stock(void);
tile_t **create_object_from_array(int **array, sfTexture *sp);
tile_t ***create_object_layer(layer_t *layer);

sfVector2i **get_center_building_path
(building_t **stock, sfVector2i *center, int *select);

sfVector2i **get_center_building
(layer_t *layer, sfVector2i *center, building_t **stock, int *select);

void create_path_to_center
(int **building, sfVector2i **center_pos, sfVector2i pos, int **bg);

int return_index_center(sfVector2i **center_pos, sfVector2i door_pos);

void window_event(sfRenderWindow *window, sfEvent *event);

int **get_map_perlin_noise(void);

void free_layer(layer_t *layer);

void put_different_layer(layer_t *map, layer_t *town, int line, int cols);

void move_pos(int **bg, sfVector2i *pos);
int nb_intersection(int **bg, int x, int y, int value);
int check_all_road(int **bg);
int *list_dir(int **bg, int x, int y);
void put_road_path
(linked_t *list_house, linked_t *list_size, layer_t *layer);
void place_building
(building_t **stock, layer_t *layer, sfVector2i **list);
void place_intersection_path(layer_t *layer, int x, int y);

void draw_layer(tile_t **obj, sfRenderWindow *window, game_t *game);

sfBool collide_rects
(sfVector2f pos1, sfIntRect rect1, sfVector2f pos2, sfIntRect rect2);

linked_t *place_random_pos_building(int **town, sfVector2i size);

game_map_t *generate_map(void);

void free_array_int(int **map);

int random_tiles(int road, int diff);

bool **create_map_colision(layer_t *layer);

void put_intersection_road(layer_t *layer);

void put_border_colision(bool **map, sfVector2i size);
void put_border_final_map(int **map, int limit, sfVector2i size);

bool **create_bool_array(int x, int y, sfBool content);
int *get_select_center_building(building_t **stock);
void replace_center_background
(int *select, building_t **stock, sfVector2i *pos, int **bg);
void put_bool_in_bool
(bool **dest, bool **src, sfVector2i pos, sfVector2i limit);

sfBool is_coll_rect_circ(sfIntRect rect, circle_t circle);

int nb_content_folder(char *folder);

pnj_t create_pnj(game_map_t *game_map, sfIntRect rect, sfVector2f pos, int nb);
pnj_t *create_all_pnj(int size, game_map_t *game_map);
void display_dialogue
(sfRenderWindow *window, game_map_t *game_map, game_t *game);

void set_position_text(dialogue_t *dialogue, sfView *view);

void put_pnj_in_map(int **map_town, game_map_t *game);


#endif
