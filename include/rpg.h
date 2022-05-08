/*
** EPITECH PROJECT, 2022
** rpg.h
** File description:
** rpg
*/

#ifndef RPG_H_
    #define RPG_H_
    #include <SFML/Audio.h>
    #include <SFML/Graphics.h>
    #include <SFML/System/Export.h>
    #include "dialogue.h"
    #include <stdbool.h>

static const char NAME[] = "rpg";
static const int WIDTH = 1280;
static const int HEIGHT = 720;
static const int FPS = 60;
static const int TILE = 40;

static const int P_SIZE = 100;
static const int P_MAX_HP = 100;
static const sfVector2f E_SIZE = {50, 50};
static const sfVector2f MOVE_HITBOX = {35, 25};
static const sfVector2f PLAYER_HITBOX = {30, 55};
static const int NB_ENEMIES = 20;

typedef struct game_s game_t;
typedef struct player_s player_t;
typedef struct attack_s attack_t;
typedef struct game_map_s game_map_t;
typedef struct enemy_s enemy_t;

typedef enum status_e {
    START,
    GAME,
    PAUSE,
    INV,
    COMP,
    OPTION,
    END,
} status_t;

typedef enum action_e {
    up,
    right,
    down,
    left,
    attack,
    dodge,
    keypause,
    keyinv,
    keycomp,
    interact,
    keyitem1,
    keyitem2,
    keyitem3,
    keyitem4,
    null
} action_t;

typedef enum itemid_e {
    hp_pot,
    dmg_pot,
    none
} itemid_t;

typedef struct item_s {
    int type;
    float use;
    sfTexture *spritesheet;
    sfRectangleShape *rectshape;
    sfIntRect rect_sprit;
    sfVector2f pos;
    sfBool is_on;
} item_t;

typedef struct invplace_s {
    sfBool is_fill;
    int id;
    sfBool is_occup;
    sfRectangleShape *rect;
    sfTexture *spritesheet;
    sfVector2f pos;
    sfIntRect basic;
    sfIntRect equip;
} invplace_t;

typedef struct inv_item_s {
    item_t *item;
    int nbr;
    int max;
    sfBool is_equip;
    sfBool can_equip;
    void (*deplace_in_inv)
        (struct inv_item_s **, sfRenderWindow *, game_t *, int id);
} inv_item_t;

typedef struct equip_item_s {
    item_t *item;
    int item_id;
    int nbr;
    int max;
} equip_item_t;

typedef struct inventory_s {
    sfBool  all_fill;
    sfBool is_move;
    int id;
    invplace_t **place;
    invplace_t **equip;
    equip_item_t **itemequip;
    inv_item_t **iteminv;
} inventory_t;

typedef enum anim_state_e {
    MOVE,
    IDLE,
    DODGE,
    ATTACK1,
    ATTACK2,
    ATTACK3
} anim_state_t;

typedef enum att_state_e {
    inactive,
    startup,
    active_hitbox,
    recovery,
    finish
} att_state_t;

typedef struct gameobject_s {
    sfVector2f pos;
    sfVector2f vel;
    sfRectangleShape *rect;
} gameobject_t;

typedef struct circle_s {
    int x;
    int y;
    int radius;
} circle_t;

typedef struct input_s {
    action_t action;
    sfBool pressed;
    sfKeyCode key;
    sfBool is_done;
} input_t;

typedef struct bar_s {
    sfVector2f pos;
    sfRectangleShape *under;
    sfRectangleShape *over;
} bar_t;

typedef struct dodge_s {
    float cd;
    float update;
    sfVector2f base_vel;
    sfBool is_dodge;
    int cost;
} dodge_t;

typedef struct sound_s {
    sfSound *sound;
    sfSoundBuffer *soundbuf;
} sound_t;

struct attack_s {
    circle_t *hitbox;
    sfCircleShape **show;
    float damage;
    sfBool is_active;
    int *enemy_att;
    sfBool activate;
    att_state_t state;
    float last_time;
    sound_t *sound;
    sfBool is_played;
    void (*update_pos)(player_t *player, attack_t *);
};

typedef struct levl_s {
    int lvl;
    int xp;
    int ptc;
    int max_xp;
} levl_t;

typedef struct particle_s {
    sfRectangleShape **particles;
    float last_time;
} particle_t;

typedef struct player_anim_s {
    sfIntRect texture_rect;
    float last_time;
    anim_state_t last_anim;
} player_anim_t;

struct player_s {
    gameobject_t *obj;
    sfIntRect hitbox;
    sfIntRect legs;
    sfVector2f last_dir;
    dodge_t dodge;
    levl_t levl;
    float shield;
    sfTexture *spritesheet;
    player_anim_t anims;
    float speed;
    float dodge_speed;
    float dtime;
    int hp;
    float last_time;
    float last_dodge;
    float time_hit;
    float stamina;
    float max_stamina;
    bar_t *hp_bar;
    bar_t *stamina_bar;
    sfBool invincible;
    float invincible_dur;
    float last_action;
    circle_t att_range;
    float last_attack;
    attack_t *attack1;
    attack_t *attack2;
    attack_t *attack3;
    particle_t **walk_particle;
    void (*move)(player_t *, input_t *, game_t *, float);
};

typedef struct my_music_s {
    sfMusic *music;
} my_music_t;

typedef struct button_s {
    sfRectangleShape *rect;
    sfVector2f pos;
    sfTexture *spritesheet;
    sfIntRect button;
    sfIntRect highlight;
    sfIntRect pressed;
    sound_t *press_sound;
    sfBool is_on;
    sound_t sound;
    void (*update)(struct button_s *, sfRenderWindow *, game_t *);
    void (*action)
        (struct button_s *, sfRenderWindow *, game_t *game);
} button_t;

typedef struct allbutton_s {
    button_t **setingsbouton;
    button_t **pausebouton;
    button_t **endbouton;
    button_t **startbouton;
} allbutton_t;

typedef struct comp_s {
    sfBool is_on;
    sfBool is_take;
    sfRectangleShape *rect;
    sfVector2f pos;
    sfTexture *spritesheet;
    sfIntRect unavailable;
    sfIntRect available;
    sfIntRect taken;
    int cost_pc;
    char *type;
    float max_stamina;
    float speed;
    float hp;
    float shield;
    float damage1;
    float damage2;
    float damage3;
    void (*get_comp)
        (struct comp_s *, sfRenderWindow *, game_t *game);
    void (*comp_carac)
        (struct comp_s *, sfRenderWindow *, game_t *game);
} comp_t;

typedef struct allcomp_s {
    comp_t **damage;
    comp_t **tank;
    comp_t **special;
} allcomp_t;

typedef struct pnj_s {
    gameobject_t *obj;
    int state;
    circle_t range;
} pnj_t;

typedef struct knockback_s {
    bool is_kb;
    sfVector2f dir;
    float duration;
    float last_time;
    float speed;
} knockback_t;

struct enemy_s {
    gameobject_t *obj;
    sfIntRect hitbox;
    float speed;
    float dtime;
    float last_time;
    int hp;
    circle_t activate;
    knockback_t knockback;
    void (*update)(game_t *, enemy_t *);
};

typedef struct item_inuse_s {
    equip_item_t *item_use;
    invplace_t *item_place;
} item_inuse_t;

struct game_s {
    pnj_t *pnj;
    dialogue_t *dialogue;
    sfClock *clock;
    float last_time;
    input_t *inputs;
    player_t *player;
    inventory_t inv;
    allbutton_t bouttons;
    allcomp_t comps;
    float soundvolume;
    float music_volume;
    int game_status;
    item_inuse_t **item_equip_g;
    sfView *view;
    bool **collisions;
    enemy_t **enemies;
    sfTexture *spritesheet;
};

// BOUTTON
void addbouton(game_t *game);
button_t *creat_button(sfRectangleShape *rect, sfIntRect btrect,
sfVector2f pos, sfTexture *Texture);
void change_state(button_t *button, sfRenderWindow *window, game_t *game);
void update_pos_boutons(button_t **to_update, game_t *game);
void quite_game(button_t *boutton, sfRenderWindow *window,
game_t *game);
void option_game(button_t *boutton, sfRenderWindow *window,
game_t *game);
void lunch_game(button_t *boutton, sfRenderWindow *window,
game_t *game);
void back_menu(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_up_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_down_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_left_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_rigth_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_attak_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_dash_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_comp_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
void change_inv_input(button_t *boutton, sfRenderWindow *window,
game_t *game);
button_t **initpauseboutton(void);
void slider_music_volume(button_t *boutton, sfRenderWindow *window,
game_t *game);

// COMP
comp_t *comp_creat(sfRectangleShape *rect, sfIntRect ctrect,
sfVector2f pos);
void addcomp(game_t *game);
void display_comp(comp_t *comp, sfRenderWindow *window,
game_t *game);
void get_comp_buf(comp_t *comp, sfRenderWindow *window,
game_t *game);
void check_comp_available(int id, game_t *game, comp_t **comp);
void dmg_comp_cost_one_tow(comp_t **damage);
void dmg_comp_cost_three_four(comp_t **damage);
void dmg_comp_cost_five(comp_t **damage);
void tank_comp_cost_one_tow(comp_t **tank);
void tank_comp_cost_three_four(comp_t **tank);
void tank_comp_cost_five(comp_t **tank);
void special_comp_cost_one_tow(comp_t **special);
void special_comp_cost_three_four(comp_t **special);
void special_comp_cost_five(comp_t **special);
comp_t **init_damage_comp(void);
comp_t **init_tank_comp(void);
comp_t **init_get_comp_buf(void);
void display_stat(sfRenderWindow *window, game_t *game);
void use_item(game_t *game);
void print_comp_stat(comp_t *comp, sfRenderWindow *window,
game_t *game);

//INV
void follow_mouse(inv_item_t **item, sfRenderWindow *window,
game_t *game, int id);
void init_item_use(game_t *game);
void update_equip(game_t *game, sfRenderWindow *window);
void init_inv(game_t *game);
void free_inventory(game_t *game);

// MENU
void main_menu(sfRenderWindow *window, game_t *game);
void pause_menu(sfRenderWindow *window, game_t *game);
void comp_menu(sfRenderWindow *window, game_t *game);
void inv_menu(sfRenderWindow *window, game_t *game, sfEvent event);
void option(sfRenderWindow *window, game_t *game);
button_t **initstartboutton(void);
button_t **initsettingsboutton(void);
button_t **initcompboutton(void);
button_t **initinvboutton(void);

// UTILS
float get_time_sec(sfClock *clock);
sfVector2f mouse_position(sfRenderWindow *window, game_t *game);
sfBool is_in_square(sfVector2f pos, sfFloatRect rect);
void move_rect(sfIntRect *rect, int offset, int max_value);
void print_text(sfRenderWindow *window, char *str, sfVector2f pos,
sfVector2f size);
char *my_nbr_to_char(int nb, char *nbr);

// WINDOW
int create_window(void);

// GAME
void game_loop(sfRenderWindow *window, sfEvent event);
void game_event(sfRenderWindow *window, sfEvent event, game_t *game);
void update_game(game_t *game);
void apply_game(sfRenderWindow *window, game_t *game, game_map_t *game_map);
void update_delta_time(game_t *game);
void free_game(game_t *game, game_map_t *game_map);
void free_game_map(game_map_t *game_map);
sfVector2f normalize_vec(sfVector2f vec);
sfBool is_coll_rect_circ(sfIntRect rect, circle_t circle);
sfBool is_coll_point_circ(sfVector2f point, circle_t circle);

// INPUTS
input_t *create_inputs(void);
void change_input(sfRenderWindow *window, game_t *game, input_t *input);
int get_action_id(input_t *inputs, action_t act);
void go_pause(game_t *game, sfRenderWindow *window);
void go_comp(game_t *game, sfRenderWindow *window);
void go_inv(game_t *game, sfRenderWindow *window);

// PLAYER
player_t *create_player(game_t *game);
void move_player(player_t *player, input_t *inputs, game_t *game, float dtime);
void update_player(game_t *game);
void apply_move(player_t *player, sfVector2f dir, float speed, float dtime);
void apply_friction(player_t *player, float friction);
void free_player(player_t *player);
void update_player_hitbox(player_t *player);
void create_stats(player_t *player);
// DODGE
void setup_dodge
(player_t *player, input_t *inputs, sfClock *clock, float dtime);
void do_dodge(player_t *player, input_t *inputs, sfClock *clock, float dtime);
// ATTACK
void create_attacks(player_t *player, game_t *game);
void free_attack(attack_t *attack);
void update_pos_slash(player_t *player, attack_t *slash);
void update_pos_pierce(player_t *player, attack_t *pierce);
void update_attack(game_t *game, player_t *player, sfClock *clock);
void update_hitbox(game_t *game, player_t *player, sfClock *clock);
void reset_attacks(player_t *player);
void is_reset_attacks(player_t *player, sfClock *clock);
void startup_attack(game_t *game, player_t *player, sfClock *clock);
void player_attack(game_t *game, player_t *player, sfClock *clock);
attack_t *create_slash(player_t *player, game_t *game);
attack_t *create_pierce_attack(player_t *player, game_t *game);
void check_hit(game_t *game, attack_t *atk);
// ANIMATIONS
void update_player_anim(player_t *player, game_t *game);
void update_player_attack_anim(player_t *player, game_t *game);
void update_player_attack1_anim(player_t *player, game_t *game);
void update_player_attack2_anim(player_t *player, game_t *game);
void update_player_attack3_anim(player_t *player, game_t *game);
// PARTICLE
particle_t **particle_list_append(particle_t **list, particle_t *append);
void particle_list_pop(particle_t **list, int id);
particle_t *create_walk_particle(game_t *game, player_t *player);
void update_particles(game_t *game, particle_t **particles);
void apply_particles
(sfRenderWindow *window, game_t *game, particle_t **particles);
void free_particle(particle_t *particle);
void set_random_position(sfRectangleShape *shape, player_t *player);
// COLLIDE
void collide_x(player_t *player, bool **collisions);
void collide_y(player_t *player, bool **collisions);

// BAR
bar_t *create_bar
(sfVector2f pos, sfVector2f size, sfColor over, sfColor under);
void apply_bar(game_t *game, bar_t *bar, sfRenderWindow *window);
void update_bar(bar_t *bar, float current, float max);
void free_bar(bar_t *bar);

// GAMEOBJECT
gameobject_t *create_gameobject(void);
void free_gameobject(gameobject_t *obj);

// ENEMY
void enemy_collide_x(enemy_t *enemy, bool **collisions);
void enemy_collide_y(enemy_t *enemy, bool **collisions);
void free_enemy(enemy_t *enemy);
enemy_t *create_enemy(game_t *game, sfVector2f pos);
void spawn_random_enemies(game_t *game, int nb);
void update_enemy_anim(game_t *game, enemy_t *enemy);

// SOUND
sound_t *create_sound(const char *file, game_t *game);
void destroy_sound(sound_t *sound);

void change_input(sfRenderWindow *window, game_t *game, input_t *input);
char *my_strcat(char *dest, char *src);

#endif /* !RPG_H_ */
