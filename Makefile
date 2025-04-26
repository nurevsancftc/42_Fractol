NAME = fractol

CC = cc
CFLAGS = -Wall -Wextra -Werror

RM = rm -rf

MLX_DIR = ./minilibx-linux
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

SRCS = calculate.c \
		color.c \
		fract.c \
		fractol.c \
		funcs.c \
		hook.c 	

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(MLX_FLAGS)

$(MLX):
	make -C ./minilibx-linux

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
