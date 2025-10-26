NAME = fractol
NAME_BONUS = fractol_bonus
CC = cc
CFLAGS = -Wall -Werror -Wextra
RM = rm -f
SRC = srcs/main.c \
		srcs/colouring_mandelbrot.c \
		srcs/colouring_julia.c \
		srcs/complex_operations1.c \
		srcs/complex_operations2.c \
		srcs/hook_julia.c \
		srcs/hook_mandel.c \
		srcs/julia.c \
		srcs/mandelbrot.c \
		srcs/move.c \
		srcs/parsing.c \
		srcs/utils.c \

SRC_BONUS = srcs_bonus/colouring_bonus.c \
			srcs_bonus/complex_operations1_bonus.c \
			srcs_bonus/complex_operations2_bonus.c \
			srcs_bonus/fractal_bonus.c \
			srcs_bonus/hook_fractal_bonus.c \
			srcs_bonus/main_bonus.c \
			srcs_bonus/move_bonus.c \
			srcs_bonus/parsing_bonus.c \
			srcs_bonus/utils_bonus.c \

OBJS = $(SRC:.c=.o)

OBJS_BONUS = $(SRC_BONUS:.c=.o)

MLXFLAGS = -Lmlx -lmlx -lX11 -lXext -lm -lbsd

MLX = mlx/libmlx.a

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLXFLAGS) -o $@ 

$(MLX):
	$(MAKE) -C mlx

all: $(NAME) 

$(NAME_BONUS): $(MLX) $(OBJS_BONUS)
	$(CC) $(CFLAGS) $(OBJS_BONUS) $(MLXFLAGS) -o $@

bonus: $(NAME_BONUS)

clean:
	$(RM) $(OBJS) $(OBJS_BONUS)

fclean: clean
	$(RM) $(NAME) $(NAME_BONUS)
	$(MAKE) clean -C mlx

re: fclean all

.PHONY: all clean fclean re