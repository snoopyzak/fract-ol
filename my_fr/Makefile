SRC = 	main.c 			\
		fract_init.c	\
		fract_render.c	\
		math_utils.c	\
		event_handler.c
OBJ = $(SRC:.c=.o)
NAME = fractol
LIB = libft/libft.a
FLAGS = -Wall -Wextra -Werror
RM = rm -f
CC = cc

all: $(NAME)

$(NAME): $(OBJ)
	@make -C libft
	@$(CC) $(FLAGS) -o $(NAME) $(OBJ) $(LIB) -lmlx -lXext -lX11 -lm
	@echo "fractol is ready to use"

clean:
	@make clean -C libft
	@$(RM) $(OBJ)
	@echo "deleted object files"

fclean: clean
	@make fclean -C libft
	@$(RM) $(NAME)
	@echo "fractol is deleted"

re: fclean all