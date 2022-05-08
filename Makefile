##
## EPITECH PROJECT, 2021
## Makefile
## File description:
## Makefile
##

SRC	=	src/main.c										\
		src/window.c									\
		src/input.c										\
		src/sf_tools.c									\
		src/pause/menu_pause.c							\
		src/option/option_menu.c 						\
		src/option/input_action.c						\
		src/option/input_change.c						\
		src/bouttons/create_buttons.c					\
		src/menu/main_menu.c							\
		src/game/game.c									\
		src/game/game_event.c							\
		src/game/update_game.c							\
		src/game/apply_game.c							\
		src/game/free_game.c							\
		src/player/player.c								\
		src/player/move.c								\
		src/player/update_player.c						\
		src/player/dodge.c								\
		src/bars/bar.c									\
		src/player/attack/create_attack.c				\
		src/player/attack/update_pos.c					\
		src/player/attack/update_attack.c				\
		src/player/attack/attack.c						\
		src/player/attack/reset_attacks.c				\
		src/player/attack/startup_attack.c				\
		src/map/map.c									\
		src/map/utils.c									\
		src/map/get_map.c								\
		src/gameobject/gameobject.c						\
		src/map/utils2.c								\
		src/map/my_arrdup.c								\
		src/map/utils3.c								\
		src/map/create/create_function.c				\
		src/map/create/create_map_csv.c					\
		src/map/linked_list/list_lib.c					\
		src/map/linked_list/my_putlist.c				\
		src/map/town/create_town.c						\
		src/map/town/building/create_building.c			\
		src/map/town/utils/free_utils.c					\
		src/map/town/get_center_town.c					\
		src/map/town/utils/utils.c						\
		src/map/town/building/place_building.c			\
		src/map/town/create_background.c				\
		src/map/town/building/place_building_path.c		\
		src/map/town/building/check_building_pos.c		\
		src/map/town/utils/create_utils.c				\
		src/map/town/building/place_building_utils.c	\
		src/map/town/utils/lib_utils.c					\
		src/map/town/building/center_building.c			\
		src/map/town/building/create_building_path.c	\
		src/perlin_noise/perlin_noise.c					\
		src/perlin_noise/perlin_noise_utils.c			\
		src/perlin_noise/permutation.c					\
		src/perlin_noise/utils.c						\
		src/perlin_noise/map_perlin_noise.c				\
		src/map/town/put_layer.c						\
		src/map/town/road/put_road_path.c				\
		src/map/town/road/put_road_path_utils.c			\
		src/map/town/road/intersection_road.c			\
		src/map/town/road/intersection_road_utils.c		\
		src/player/update_player2.c						\
		src/dialogue/dialogue.c							\
		src/time.c					        			\
		src/competencies/comp_menu.c					\
		src/competencies/go_comp.c						\
		src/competencies/display_text_comp.c			\
		src/competencies/display_comp_stat.c			\
		src/competencies/creat_comp.c					\
		src/competencies/init_comp.c					\
		src/competencies/init_dmg_comp.c 				\
		src/competencies/init_tank_comp.c				\
		src/competencies/init_special_comp.c			\
		src/competencies/comp.c							\
		src/inventory/menu_inv.c						\
		src/inventory/init_inv.c						\
		src/inventory/free_inv.c						\
		src/inventory/inventory_intput.c				\
		src/bouttons/init_menu_boutons.c				\
		src/bouttons/init_option_bouttons.c 			\
		src/bouttons/init_pause_bouttons.c				\
		src/menu/action_menu.c							\
		src/move_rect.c									\
		src/player/anims/update_player_anim.c			\
		src/player/anims/update_player_attack_anim.c	\
		src/player/anims/update_player_attack1_anim.c	\
		src/player/anims/update_player_attack2_anim.c	\
		src/player/anims/update_player_attack3_anim.c	\
		src/particle/walk_particle.c					\
		src/particle/particle_list.c					\
		src/particle/set_random_position.c				\
		src/game/collide.c								\
		src/dialogue/create_dialogue.c					\
		src/dialogue/dialogue_text.c					\
		src/dialogue/dialogue_utils.c					\
		src/map/town/road/intersection_condition.c		\
		src/map/town/create_colision_map.c				\
		src/map/town/put_border_map.c					\
		src/map/town/utils2.c							\
		src/game/pnj.c									\
		src/game/pnj_dialogue.c							\
		src/player/player_collision.c					\
		src/enemy/enemy.c								\
		src/normalize_vec.c								\
		src/enemy/collide.c								\
		src/player/attack/check_hit.c					\
		src/game/free_map.c								\
		src/map/town/create_pnj.c						\
		src/enemy/spawn_random.c						\
		src/sound.c										\
		src/enemy/update_anim.c							\
		src/player/create_stats.c

OBJ	=	$(SRC:.c=.o)

CPPFLAGS = -I include

CFLAGS = -Wall -Wextra

LDFLAGS = -L lib

LDLIBS = -lmy -lm

CSFML = -lcsfml-graphics -lcsfml-audio -lcsfml-system -lcsfml-window

NAME	=	my_rpg

all:	$(NAME)

$(NAME): $(OBJ)
		$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(CSFML)

debug: CPPFLAGS += -g3
debug: re

clean:
		$(RM) $(OBJ)

fclean:
		make clean
		$(RM) $(NAME)

re:	fclean all

.PHONY:	re all fclean clean debug
