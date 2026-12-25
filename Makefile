CC = clang

CFLAGS = -Wall -Wextra -Werror -Iinclude -g -O0 \
         -fsanitize=address \
         -fno-omit-frame-pointer

LDFLAGS = -fsanitize=address

SRC = src/main.c \
      src/lexer.c \
      src/parser.c \
      src/solver.c \
      src/data_struct/list.c \
      src/data_struct/stack.c \
      src/data_struct/tree.c \
      src/utils/math_lib.c \
      src/utils/mystr.c \
      src/equations/linear.c \
      src/equations/quadratic.c

OBJ = $(SRC:.c=.o)
HEADERS = $(wildcard include/*.h)

NAME = equation-solver

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ): $(HEADERS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
