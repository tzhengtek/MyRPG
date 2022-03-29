/*
** EPITECH PROJECT, 2022
** map.c
** File description:
** map
*/

#include "map.h"
#include "my.h"

char **my_create_array(int x, int y)
{
    char **array = malloc(sizeof(char *) * (x + 1));

    array[x] = NULL;
    for (char i = 0; i < x; i++) {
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

void get_csv(char *filepath)
{
    char *map_str = get_map(filepath);
    char **array = str_to_array(map_str, '\n', '\0');
    char ***split = return_big_map(array);
    int **map = create_map_int(split);

    for (int i = 0; map[i] != NULL; i++) {
        for (int j = 0; map[i][j] != -2; j++)
            printf("%d ", map[i][j]);
        printf("\n");
    }
    free_all(split, array, map_str, map);
}
