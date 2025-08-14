NAME	=	philo

FILES	=	utils \
			philo \
			error \
			init \
			init_philo \
			leave \
			routine \
			time_print \
			solo \
		
SRCS_DIR = src/
SRCS = $(addprefix $(SRCS_DIR), $(addsuffix .c, $(FILES)))

OBJ_DIR = obj/
OBJ =	$(addprefix $(OBJ_DIR), $(addsuffix .o, $(FILES)))

CC =	cc

CFLAGS	=	-Wall -Wextra -Werror -pthread -g # -fsanitize=thread -fsanitize=address

$(OBJ_DIR)%.o: $(SRCS_DIR)%.c
			@mkdir -p $(OBJ_DIR)
			@$(CC) $(CFLAGS) -c $< -o $@

$(NAME): ${OBJ}
		$(CC) $(CFLAGS) -o $(NAME) ${OBJ}

all:	${NAME}

clean:
		rm -rf ${OBJ_DIR}

fclean:	clean
		rm -f ${NAME}

re:	fclean all

.PHONY: all clean fclean re