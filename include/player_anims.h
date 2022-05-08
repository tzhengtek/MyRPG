/*
** EPITECH PROJECT, 2022
** player_anims.h
** File description:
** player_anims
*/

#ifndef PLAYER_ANIMS_H_
    #define PLAYER_ANIMS_H_
    #include <SFML/Graphics.h>

static const int SPRITE_W = 32;
static const int SPRITE_H = 32;

// RUN
static const int MAX_OFFSET_RUN = 192;
static const float RUN_UPDATE = 0.1;
static const sfIntRect A_RUN_RIGHT = {0, 0, SPRITE_W, SPRITE_H};
static const sfIntRect A_RUN_LEFT = {0, 32, SPRITE_W, SPRITE_H};
static const sfIntRect A_RUN_UP = {0, 64, SPRITE_W, SPRITE_H};
static const sfIntRect A_RUN_DOWN = {0, 96, SPRITE_W, SPRITE_H};

// IDLE
static const int MAX_OFFSET_IDLE = 64;
static const float IDLE_UPDATE = 0.7;
static const sfIntRect A_IDLE_RIGHT = {0, 128, SPRITE_W, SPRITE_H};
static const sfIntRect A_IDLE_LEFT = {0, 160, SPRITE_W, SPRITE_H};
static const sfIntRect A_IDLE_UP = {0, 192, SPRITE_W, SPRITE_H};
static const sfIntRect A_IDLE_DOWN = {0, 224, SPRITE_W, SPRITE_H};

// ATTACK
static const int MAX_OFFSET_SLASH = 288;
static const float SLASH_STARTUP = 0.25;
static const float SLASH_ACTIVE = 0.175;
static const float SLASH_RECOVERY = 0.15;
static const sfIntRect A_ATTACK_SLASH_RIGHT = {0, 256, SPRITE_W, SPRITE_H};
static const sfIntRect A_ATTACK_SLASH_LEFT = {0, 288, SPRITE_W, SPRITE_H};
static const sfIntRect A_ATTACK_SLASH_UP = {0, 320, SPRITE_W, SPRITE_H};
static const sfIntRect A_ATTACK_SLASH_DOWN = {0, 352, SPRITE_W, SPRITE_H};

static const int MAX_OFFSET_SPIKE = 192;
static const float SPIKE_STARTUP = 0.25;
static const float SPIKE_ACTIVE = 0.15;
static const float SPIKE_RECOVERY = 0.1;
static const sfIntRect A_ATTACK_SPIKE_RIGHT = {0, 384, SPRITE_W, SPRITE_H};
static const sfIntRect A_ATTACK_SPIKE_LEFT = {0, 416, SPRITE_W, SPRITE_H};
static const sfIntRect A_ATTACK_SPIKE_UP = {0, 448, SPRITE_W, SPRITE_H};
static const sfIntRect A_ATTACK_SPIKE_DOWN = {0, 480, SPRITE_W, SPRITE_H};

#endif /* !PLAYER_ANIMS_H_ */
