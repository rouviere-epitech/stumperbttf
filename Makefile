##
## EPITECH PROJECT, 2026
## Head
## File description:
## Build rules for the head stumper.
##


NAME = head

CC	=	epiclang
CFLAGS = -W -Wall -Wextra -Werror -Iinclude

SRC	=	lib/my_put_nbr.c \
		lib/my_strlen.c \
		lib/my_puterr.c \
		lib/is_digit.c \
		src/main.c \
		src/write_all.c \
		lib/my_putchar.c \
		lib/my_putstr.c	\
		src/string_utils.c \
		src/errno_messages.c \
		src/error_report.c \
		src/header.c \
		src/parse_count.c \
		src/parse_options.c \
		src/process.c

OBJ =	$(SRC:.c=.o)

all:	$(NAME)

$(NAME):	$(OBJ)
	$(CC) -o $@ $(OBJ)

clean:
	$(RM) $(OBJ)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

%.o:	%.c
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: all clean fclean re
