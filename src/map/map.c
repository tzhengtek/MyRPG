/*
** EPITECH PROJECT, 2022
** map.c
** File description:
** map
*/

#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include "my.h"
#include "map.h"

char **my_create_array(int x, int y)
{
    char **array = malloc(sizeof(char *) * (x + 1));

    array[x] = NULL;
    for (int i = 0; i < x; i++) {
        array[i] = malloc(sizeof(char) * (y + 1));
        array[i][y] = '\0';
    }
    return array;
}

char **my_arrdup(char **src)
{
    int j = 0;
    char **dest = malloc(sizeof(char *) * (nb_line(src) + 1));

    if (dest == NULL)
        return NULL;
    dest[nb_line(src)] = NULL;
    for (int i = 0; src[i] != NULL; i++) {
        dest[i] = malloc(sizeof(char) * (my_strlen(src[i]) + 1));
    }
    for (int i = 0; src[i] != NULL; i++) {
        for (j = 0; src[i][j] != '\0'; j++)
            dest[i][j] = src[i][j];
        dest[i][j] = '\0';
    }
    return dest;
}

char ***return_big_map(char **array)
{
    char **line = str_to_array(array[0], ',', '\0');
    int size = nb_line(array);
    char ***split = malloc(sizeof(char **) * (size + 1));
    int j = 0;

    split[size] = NULL;
    for (int i = 1; array[i] != NULL; i++) {
        split[j] = my_arrdup(line);
        free_array(line);
        line = str_to_array(array[i], ',', '\0');
        j++;
    }
    split[j] = my_arrdup(line);
    free_array(line);
    return split;
}

int **create_map_int(char ***split)
{
    int tmp = 0;
    int j = 0;
    int **map = NULL;

    for (; split[tmp] != NULL; tmp++);
    map = malloc(sizeof(int *) * (tmp + 1));
    map[tmp] = NULL;
    for (int i = 0; i < tmp; i++) {
        for (j = 0; split[i][j] != NULL; j++);
        map[i] = malloc(sizeof(int) * (j + 1));
        map[i][j] = -2;
    }
    for (int i = 0; split[i] != NULL; i++) {
        for (int j = 0; split[i][j] != NULL; j++)
            map[i][j] = my_getnbr(split[i][j]);
    }
    return map;
}

int count_obj(int *map, int count)
{
    for (int j = 0; map[j] != -2; j++) {
        if (map[j] != -1)
            count++;
    }
    return count;
}

int count_nb_object(int **map)
{
    int count = 0;

    for (int i = 0; map[i] != NULL; i++)
        count = count_obj(map[i], count);
    return count;
}

sfIntRect create_rect(int top, int left, int width, int height)
{
    sfIntRect rectangle;

    rectangle.top = top;
    rectangle.left = left;
    rectangle.width = width;
    rectangle.height = height;
    return rectangle;
}

void get_rect_from_spritesheet(tile_t **obj, map_t *map, sfTexture *sp)
{
    int id = obj[map->tmp]->id;
    int x = 0;
    int y = 0;
    sfIntRect rectangle;

    for (int i = 0; i <= id; i++) {
        y++;
        if (i % 15 == 0) {
            x++;
            y = 0;
        }
    }
    x--;
    sfRectangleShape_setSize(obj[map->tmp]->obj->rect, (sfVector2f) {32, 32});
    rectangle = create_rect(x * 32, y * 32, 32, 32);
    sfRectangleShape_setTexture(obj[map->tmp]->obj->rect, sp, sfTrue);
    sfRectangleShape_setTextureRect(obj[map->tmp]->obj->rect, rectangle);
}

void create_object_condition(map_t *map, tile_t **obj, sfTexture *sp)
{
    if (map->map[map->y][map->x] != -1) {
        obj[map->tmp]->obj = create_gameobject();
        obj[map->tmp]->obj->pos.x = map->y;
        obj[map->tmp]->obj->pos.y = map->x;
        obj[map->tmp]->id = map->map[map->y][map->x];
        get_rect_from_spritesheet(obj, map, sp);
        map->tmp++;
    }
}

tile_t **create_all_object(map_t *map, sfTexture *sp)
{
    int count = count_nb_object(map->map);
    tile_t **obj = malloc(sizeof(tile_t *) * (count + 1));

    for (int i = 0; i < count; i++)
        obj[i] = malloc(sizeof(gameobject_t));
    for (map->y = 0; map->map[map->y] != NULL; map->y++) {
        for (map->x = 0; map->map[map->y][map->x] != -2; map->x++)
            create_object_condition(map, obj, sp);
    }
    obj[map->tmp] = NULL;
    return obj;
}

map_t create_map(void)
{
    map_t map;

    map.map = NULL;
    map.split = NULL;
    map.array = NULL;
    map.map_str = NULL;
    map.x = 0;
    map.y = 0;
    map.tmp = 0;
    return map;
}

void create_video_better_than_mathieu(tile_t **obj)
{
    unsigned int width = WIDTH;
    unsigned int height = HEIGHT;
    int check = 0;
    sfVideoMode mode = {width, height, 32};
    sfEvent event;
    sfRenderWindow *window =
    sfRenderWindow_create(mode, NAME, sfResize | sfClose, NULL);

    sfRenderWindow_setFramerateLimit(window, FPS);
    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event)) {
            if (event.key.code == sfKeyEscape)
                sfRenderWindow_close(window);
        }
        for (int i = 0; obj[i] != NULL; i++) {
            sfRectangleShape_setPosition(obj[i]->obj->rect, (sfVector2f) {obj[i]->obj->pos.y * 32, obj[i]->obj->pos.x * 32});
            sfRenderWindow_drawRectangleShape(window, obj[i]->obj->rect, NULL);
        }
        sfRenderWindow_display(window);
    }
    sfRenderWindow_destroy(window);
}

void get_csv(char *filepath)
{
    map_t map = create_map();
    tile_t **obj = NULL;
    sfTexture *sp = sfTexture_createFromFile("/home/tzheng/Downloads/tilesets_edit/1_terrain.png", NULL);

    map.map_str = get_map(filepath);
    map.array = str_to_array(map.map_str, '\n', '\0');
    map.split = return_big_map(map.array);

    map.map = create_map_int(map.split);
    obj = create_all_object(&map, sp);


    // for (int i = 0; map.map[i] != NULL; i++) {
    //     for (int j = 0; map.map[i][j] != -2; j++)
    //         printf("%d ", map.map[i][j]);
    //     printf("\n");
    // }
    create_video_better_than_mathieu(obj);
    free_all(map);

    for (int i = 0; obj[i] != NULL; i++) {
        free_gameobject(obj[i]->obj);
        free(obj[i]);
    }

    free(obj);
}
