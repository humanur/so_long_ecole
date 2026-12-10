# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/15 13:33:55 by amsagman          #+#    #+#              #
#    Updated: 2025/04/15 13:33:58 by amsagman         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

MAKEFLAGS 			+= --no-print-directory
NAME				= so_long
LIBFT				= ./lib/libft/libft.a
MINILIBX			= ./lib/minilibx-linux/libmlx_Linux.a
SRC					= source/
GET					= lib/libft/get_next_line/
OBJ_DIR				= obj/
CC					= cc
CFLAGS				= -Wall -Werror -Wextra
RM					= rm -rf

SO_LONG				=	$(SRC)so_long.c \
						$(SRC)game.c \
						$(SRC)cont_player.c \
						$(SRC)read.c \
						$(SRC)render.c \
						$(SRC)check.c \
						$(SRC)error_check.c \
						$(GET)get_next_line.c \
						$(GET)get_next_line_utils.c 

SRCS 				= $(SO_LONG)

OBJ 				= $(patsubst $(SO_LONG)%.c,$(OBJ_DIR)%.o,$(SRCS))

COLOR_YELLOW	=	\033[0;33m \033[1m
COLOR_GREEN		=	\033[0;32m \033[1m
COLOR_RED		=	\033[0;31m \033[1m
COLOR_END		=	\033[0m

all: 				$(NAME)

$(NAME): 			$(OBJ) $(LIBFT) $(MINILIBX)
					@$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -Lmlx -lmlx -Llib/minilibx-linux -Imlx_linux -lXext -lX11 -lm -lz  -o $(NAME)
					@echo "\n\e[1m$(COLOR_YELLOW)$(NAME)	$(COLOR_GREEN)[is ready!]\e[0m\n$(COLOR_END)"

$(LIBFT):
					@make -C ./lib/libft

$(MINILIBX):
					@make -C ./lib/minilibx-linux
clean:
					@$(RM) -r $(OBJ_DIR)
					@make clean -C ./lib/libft
					@make clean -C ./lib/minilibx-linux
					@echo "\n\e[1m$(COLOR_YELLOW)objects	$(COLOR_RED)[are deleted!]\e[0m$(COLOR_END)"

fclean: 			clean
					@$(RM) $(NAME)
					@$(RM) $(LIBFT)
					@echo "\e[1m$(COLOR_YELLOW)$(NAME)	$(COLOR_RED)[is deleted!]\e[0m\n$(COLOR_END)"

re: 				fclean all

.PHONY: 			all clean fclean re

