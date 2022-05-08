/*
** EPITECH PROJECT, 2022
** sound.c
** File description:
** sound
*/

#include <stdlib.h>
#include "rpg.h"

sound_t *create_sound(const char *file, game_t *game)
{
    sound_t *struct_sound = malloc(sizeof(sound_t));
    sfSoundBuffer *buffer = sfSoundBuffer_createFromFile(file);
    sfSound *sound = sfSound_create();

    sfSound_setBuffer(sound, buffer);
    struct_sound->soundbuf = buffer;
    struct_sound->sound = sound;
    sfSound_setVolume(struct_sound->sound, game->soundvolume);
    return struct_sound;
}

void destroy_sound(sound_t *sound)
{
    sfSound_stop(sound->sound);
    sfSoundBuffer_destroy(sound->soundbuf);
    sfSound_destroy(sound->sound);
    free(sound);
}
