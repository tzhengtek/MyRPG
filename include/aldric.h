/*
** EPITECH PROJECT, 2022
** aldric
** File description:
** aldric
*/

#ifndef ALDRIC_H_
#define ALDRIC_H_
#include "rpg.h"

typedef struct enemy_s {
    gameobject_t *obj;
} enemy_t;

gameobject_t *create_gameobject(void);
void free_gameobject(gameobject_t *obj);

enemy_t *create_enemy(void);
void free_enemy(enemy_t *enemy);

float **procedural_create_map(int size_x, int size_y);
int *create_permutation_table(int size);
float perlin_noise(float x, float y, int *permutation);

#endif /* !ALDRIC_H_ */
