SRCS = $(wildcard mandatory/srcs/*.c) $(wildcard mandatory/srcs/*/*.c) $(wildcard mandatory/srcs/*/*/*.c)

OBJS = ${SRCS:.c=.o}

BONUS_SRCS = $(wildcard bonus/srcs/*.c) $(wildcard bonus/srcs/*/*.c) $(wildcard bonus/srcs/*/*/*.c)

BONUS_OBJS = ${BONUS_SRCS:.c=.o}

CC = gcc

RM = rm -f

CFLAGS = -Werror -Wextra -Werror -Imandatory/includes -Ibonus/includes -I${MLX_PATH} -g

MLX_FLAGS = -L${MLX_PATH} -lmlx -L/usr/lib -Imlx -lXext -lX11 -lm -lz

MLX_PATH = ./mlx

MLX_NAME = libmlx.a

MLX = ${MLX_PATH}/${MLX_NAME}

LIBFT_PATH = ./libft

LIBFT_NAME = libft.a

LIBFT = ${LIBFT_PATH}/${LIBFT_NAME}

NAME = miniRT

BONUS = miniRT_bonus

%.o: %.c
	@$(CC) ${CFLAGS} -I/usr/include -I${MLX_PATH} -Ilibft -O3 -c $< -o $@

all: ${NAME}

${LIBFT}:
		make -sC ${LIBFT_PATH}
${MLX} :
		make -sC ${MLX_PATH}

$(NAME):  ${OBJS} ${LIBFT}  ${MLX} 
	@$(CC) ${CFLAGS} ${OBJS}  ${MLX_FLAGS} -L${LIBFT_PATH} -lft -Ilibft -o $(NAME)
	@echo "Build success!!!!!!!!"

$(BONUS):  ${BONUS_OBJS} ${LIBFT}  ${MLX} 
	@$(CC) ${CFLAGS} ${BONUS_OBJS}  ${MLX_FLAGS} -L${LIBFT_PATH} -lft -Ilibft -o $(BONUS)
	@echo "Build success!!!!!!!!"

bonus: ${BONUS}

clean:
		make -sC ${MLX_PATH} clean
		make -sC ${LIBFT_PATH} clean
		rm -rf ${OBJS}
		rm -rf ${BONUS_OBJS}

fclean:  clean
		make -sC ${LIBFT_PATH} fclean
		rm -rf ${NAME}
		rm -rf ${BONUS}

re:  fclean all
