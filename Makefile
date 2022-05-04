##
## EPITECH PROJECT, 2021
## Makefile
## File description:
## Makefile
##

SRC	=	src/main.c										\
		src/window.c									\
		src/input.c										\
		src/get_time_sec.c								\
		src/sf_tools.c									\
		src/bouttons/create_buttons.c					\
		src/bouttons/menu_bouttons.c					\
		src/menu/main_menu.c							\
		src/game/game.c									\
		src/game/game_event.c							\
		src/game/update_game.c							\
		src/game/apply_game.c							\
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
		src/map/create_function.c						\
		src/map/utils3.c								\
		src/map/create_map_csv.c						\
		src/move_rect.c									\
		src/player/anims/update_player_anim.c			\
		src/player/anims/update_player_attack_anim.c	\
		src/player/anims/update_player_attack1_anim.c	\
		src/player/anims/update_player_attack2_anim.c	\
		src/particle/walk_particle.c					\
		src/particle/particle_list.c					\

OBJ	=	$(SRC:.c=.o)

CPPFLAGS = -I include

LDFLAGS = -L lib

LDLIBS = -lmy -lm

CSFML = -lcsfml-graphics -lcsfml-audio -lcsfml-system -lcsfml-window

NAME	=	rpg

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

.PHONY:	re all fclean clean
