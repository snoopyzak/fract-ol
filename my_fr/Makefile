SRC = 	main.c 			\
		fract_init.c	\
		fract_render.c	\
		math_utils.c	\
		event_handler.c
OBJ = $(SRC:.c=.o)
NAME = fract-ol
LIB = libft/libft.a
FLAGS = -Wall -Wextra -Werror
RM = rm -f
CC = cc

all: $(NAME)

$(NAME): $(OBJ)
	@make -C libft
	@$(CC) $(FLAGS) -o $(NAME) $(OBJ) $(LIB) -lmlx -lXext -lX11
	@echo "Fract-ol is ready to use"

clean:
	@make clean -C libft
	@$(RM) $(OBJ)
	@echo "Object files are deleted"

fclean: clean
	@make fclean -C libft
	@$(RM) $(NAME)
	@echo "Fract-ol is deleted"

re: fclean all