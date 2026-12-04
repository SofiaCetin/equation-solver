CC = gcc

CFLAGS = -Wall -Wextra -Werror -Iinclude

SRC = src/main.c \
      src/lexer.c \
      src/parser.c \
      src/data_struct/list.c \
      src/data_struct/stack.c \
      src/utils/math_lib.c \
      src/utils/mystr.c

OBJ = $(SRC:.c=.o)
HEADERS = $(wildcard include/*.h)

NAME = equation-solver

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ): $(HEADERS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re