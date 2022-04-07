/*
** EPITECH PROJECT, 2022
** create_map__csv.c
** File description:
** create_map_csv.c
*/

#include <stdlib.h>
#include "map.h"
#include "my.h"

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
    char **line = str_to_array(array[0], ",");
    int size = nb_line(array);
    char ***split = malloc(sizeof(char **) * (size + 1));
    int j = 0;

    split[size] = NULL;
    for (int i = 1; array[i] != NULL; i++) {
        split[j] = my_arrdup(line);
        free_array(line);
        line = str_to_array(array[i], ",");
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

void get_rect_from_spritesheet(tile_t **obj, map_t *map, sfTexture *sp)
{
    int id = obj[map->tmp]->id;
    int x = 0;
    int y = 0;
    sfIntRect rectangle;

    for (int i = 0; i <= id; i++) {
        y++;
        if (i % LIMIT_SP == 0) {
            x++;
            y = 0;
        }
    }
    x--;
    sfRectangleShape_setSize(obj[map->tmp]->obj->rect, create_vec(SIZE, SIZE));
    rectangle = create_rect(x * SIZE, y * SIZE, SIZE, SIZE);
    sfRectangleShape_setTexture(obj[map->tmp]->obj->rect, sp, sfTrue);
    sfRectangleShape_setTextureRect(obj[map->tmp]->obj->rect, rectangle);
}
