/*
** EPITECH PROJECT, 2022
** walk_particle.c
** File description:
** walk_particle
*/

#include <stdlib.h>
#include "rpg.h"

void set_random_color(sfRectangleShape *shape)
{
    int g = (rand() % (50 - 30 + 1)) + 30;
    int r = (rand() % (110 - 75 + 1)) + 75;
    sfColor color = {r, g, 17, 255};

    sfRectangleShape_setFillColor(shape, color);
}

void set_random_position(sfRectangleShape *shape, player_t *player)
{
    sfVector2f pos = {0, 0};

    pos.x = player->hitbox.left + 2;
    pos.x -= (rand() % 5);
    pos.y = player->hitbox.top + player->hitbox.height - 3;
    pos.y -= (rand() % 5);
    sfRectangleShape_setPosition(shape, pos);
}

void fade_walk_particles
(game_t *game, particle_t **particles, particle_t *particle, int id)
{
    sfColor color;
    float dtime = (get_time_sec(game->clock) - particle->last_time) * 60;

    if (get_time_sec(game->clock) - particle->last_time > 0.05) {
        color = sfRectangleShape_getFillColor(particle->particles[0]);
        if (color.a - 70 < 0)
            color.a = 0;
        else
            color.a -= 70;
        for (int i = 0; particle->particles[i] != NULL; i++) {
            sfRectangleShape_setFillColor(particle->particles[i], color);
        }
        particle->last_time = get_time_sec(game->clock);
        if (color.a == 0)
            particle_list_pop(particles, id);
    }
}

void set_random_size(sfRectangleShape *shape)
{
    sfVector2f size;

    size.x = (rand() % (4 - 1 + 1)) + 1;
    size.y = size.x;
    sfRectangleShape_setSize(shape, size);
}

void update_particles(game_t *game, particle_t **particles)
{
    sfColor color;
    for (int i = 0; particles[i] != NULL; i++) {
        fade_walk_particles(game, particles, particles[i], i);
    }
}

void apply_particles
(sfRenderWindow *window, game_t *game, particle_t **particles)
{
    for (int i = 0; particles[i] != NULL; i++) {
        for (int j = 0; particles[i]->particles[j] != NULL; j++) {
            sfRenderWindow_drawRectangleShape
                            (window, particles[i]->particles[j], NULL);
        }
    }
}

particle_t *create_walk_particle(game_t *game, player_t *player)
{
    particle_t *particle = malloc(sizeof(particle_t));
    int nb = (rand() % (5 - 1 + 1)) + 1;

    particle->particles = malloc(sizeof(particle_t *) * (nb + 2));
    for (int i = 0; i < nb; i++) {
        particle->particles[i] = sfRectangleShape_create();
        set_random_color(particle->particles[i]);
        set_random_position(particle->particles[i], player);
        set_random_size(particle->particles[i]);
        particle->particles[i + 1] = NULL;
    }
    particle->last_time = get_time_sec(game->clock);
    return particle;
}

void free_particle(particle_t *particle)
{
    for (int i = 0; particle->particles[i] != NULL; i++)
        sfRectangleShape_destroy(particle->particles[i]);
    free(particle->particles);
    free(particle);
}
