##
## EPITECH PROJECT, 2026
## mysh
## File description:
## Makefile for minishell
##

SRC = src/main.c \
      src/prompt.c \
	  src/utils.c \
	  src/execute.c \
	  src/my_utils.c \
	  src/builtins.c \
	  src/env_list.c \
	  src/my_utils2.c \
	  src/env_list2.c \
	  src/builtins_utils.c \
	  src/parser.c \
	  src/pipes.c \
	  src/my_utils3.c \
      src/redirection.c

OBJ = $(SRC:.c=.o)

NAME = mysh

CC = clang

CFLAGS = -Wall -Wextra -I./include

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
