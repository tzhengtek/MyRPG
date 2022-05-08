/*
** EPITECH PROJECT, 2022
** create_building.c
** File description:
** create_cuilding
*/

#include <dirent.h>
#include <stdlib.h>
#include "map.h"
#include "my.h"
#include "macro_layer.h"

int nb_content_folder(char *folder)
{
    int count = 0;
    DIR *d = opendir(folder);
    struct dirent *pDirent;

    while ((pDirent = readdir(d)) != NULL) {
        if (check_is_asset_file(pDirent->d_name) == 1)
            count++;
    }
    closedir(d);
    return count;
}

static int **get_building(char *folder, char *file)
{
    int **array = NULL;
    map_t *map = NULL;
    char *save = my_strcat(folder, "/");
    char *filepath = my_strcat(save, file);

    map = get_csv(filepath);
    if (map == NULL) {
        free(save);
        free(filepath);
        return NULL;
    }
    array = my_arrdup_int(map->map, -2);
    free_stock_map(map);
    free(save);
    free(filepath);
    return array;
}

static int ***create_all_building(char *folder, int count, DIR *d)
{
    struct dirent *pDirent;
    int i = 0;
    int ***building = malloc(sizeof(int **) * (count + 1));

    building[count] = NULL;
    while ((pDirent = readdir(d)) != NULL) {
        if (check_is_asset_file(pDirent->d_name) == 1) {
            building[i] = get_building(folder, pDirent->d_name);
            i++;
        }
    }
    closedir(d);
    return building;
}

static vector_t *get_building_size(int ***building, int nb, int limit)
{
    vector_t *size = malloc(sizeof(vector_t) * nb);
    int i = 0;
    int j = 0;

    for (i = 0; building[i] != NULL; i++) {
        for (j = 0; building[i][j] != NULL; j++);
        size[i].y = j;
        for (j = 0; building[i][0][j] != limit; j++);
        size[i].x = j;
    }
    return size;
}

building_t *create_building(char *type_building)
{
    char *folder = my_strcat("maps/", type_building);
    building_t *building = malloc(sizeof(building_t));
    DIR *d = opendir(folder);

    if (d == NULL)
        return NULL;
    building->nb = nb_content_folder(folder);
    building->building = create_all_building(folder, building->nb, d);
    building->size = get_building_size(building->building, building->nb, -2);
    free(folder);
    return building;
}
