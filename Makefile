##
## EPITECH PROJECT, 2021
## Makefile
## File description:
## Makefile
##

SRC	=	src/main.c								\
		src/window.c							\
		src/input.c								\
		src/time.c					        	\
		src/sf_tools.c							\
		src/pause/menu_pause.c					\
		src/competencies/comp_menu.c			\
		src/competencies/creat_comp.c			\
		src/competencies/init_comp.c			\
		src/competencies/init_dmg_comp.c 		\
		src/competencies/init_tank_comp.c		\
		src/competencies/init_special_comp.c	\
		src/competencies/comp.c					\
		src/inventory/menu_inv.c				\
		src/option/option_menu.c 				\
		src/option/input_action.c				\
		src/option/input_change.c				\
		src/bouttons/create_buttons.c			\
		src/bouttons/init_menu_boutons.c		\
		src/bouttons/init_option_bouttons.c 	\
		src/bouttons/init_pause_bouttons.c		\
		src/menu/action_menu.c					\
		src/menu/main_menu.c					\
		src/game/game.c							\
		src/game/game_event.c					\
		src/game/update_game.c					\
		src/game/apply_game.c					\
		src/game/free_game.c					\
		src/player/player.c						\
		src/player/move.c						\
		src/player/update_player.c				\
		src/player/dodge.c						\
		src/bars/bar.c							\
		src/player/attack/create_attack.c		\
		src/player/attack/update_pos.c			\
		src/player/attack/update_attack.c		\
		src/player/attack/attack.c				\
		src/player/attack/reset_attacks.c		\
		src/player/attack/startup_attack.c		\
		src/map/map.c							\
		src/map/utils.c							\
		src/map/get_map.c						\
		src/gameobject/gameobject.c				\
		src/map/utils2.c						\
		src/map/create_function.c				\
		src/map/utils3.c						\
		src/map/create_map_csv.c

OBJ	=	$(SRC:.c=.o)

CPPFLAGS = -I include

CFLAGS = -Wall -Wextra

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

.PHONY:	re all fclean clean debug
