SRCS = mandatory/srcs/main.c mandatory/srcs/parser/add_back_cylinder.c mandatory/srcs/parser/add_back_plane.c mandatory/srcs/parser/add_back_sphere.c mandatory/srcs/parser/free_scene.c mandatory/srcs/parser/init_default_value.c mandatory/srcs/parser/parser.c mandatory/srcs/parser/range_check.c mandatory/srcs/parser/range_check_elem.c mandatory/srcs/parser/valid_atof_atoi.c mandatory/srcs/parser/valid_rgb_normaliser.c mandatory/srcs/parser/parser_utils.c mandatory/srcs/render/ray.c mandatory/srcs/render/rendering.c mandatory/srcs/render/selecting.c mandatory/srcs/render/shading.c mandatory/srcs/render/shading_utils.c mandatory/srcs/render/shadowing.c mandatory/srcs/shapes/cylinder.c mandatory/srcs/shapes/cylinder_utils.c mandatory/srcs/shapes/distance.c mandatory/srcs/shapes/plane.c mandatory/srcs/shapes/sphere.c mandatory/srcs/utils/color.c mandatory/srcs/utils/hooks0.c mandatory/srcs/utils/hooks1.c mandatory/srcs/utils/hooks2.c mandatory/srcs/utils/image_plane.c mandatory/srcs/utils/init_var.c mandatory/srcs/utils/mlx.c mandatory/srcs/utils/rotation.c mandatory/srcs/utils/translation.c mandatory/srcs/utils/vector0.c mandatory/srcs/utils/vector1.c

OBJS = ${SRCS:.c=.o}

BONUS_SRCS = bonus/srcs/shapes/bump_bonus.c bonus/srcs/render/texture_bonus.c bonus/srcs/shapes/plane_bonus.c  bonus/srcs/shapes/cone_bonus.c  bonus/srcs/shapes/cylinder_bonus.c  bonus/srcs/shapes/cylinder_utils_bonus.c  bonus/srcs/shapes/distance_bonus.c  bonus/srcs/shapes/sphere_bonus.c  bonus/srcs/utils/translation_bonus.c  bonus/srcs/utils/color_bonus.c  bonus/srcs/utils/hooks0_bonus.c  bonus/srcs/utils/hooks1_bonus.c  bonus/srcs/utils/hooks2_bonus.c  bonus/srcs/utils/hooks3_bonus.c  bonus/srcs/utils/init_var_bonus.c  bonus/srcs/utils/mlx_bonus.c  bonus/srcs/utils/vector0_bonus.c  bonus/srcs/utils/vector1_bonus.c  bonus/srcs/utils/image_plane_bonus.c  bonus/srcs/utils/rotation_bonus.c  bonus/srcs/main_bonus.c  bonus/srcs/parser/add_back_cone_bonus.c  bonus/srcs/parser/add_back_cylinder_bonus.c  bonus/srcs/parser/add_back_light_bonus.c  bonus/srcs/parser/add_back_plane_bonus.c  bonus/srcs/parser/add_back_sphere_bonus.c  bonus/srcs/parser/free_scene_bonus.c  bonus/srcs/parser/init_default_value_bonus.c  bonus/srcs/parser/parser_bonus.c  bonus/srcs/parser/range_check_bonus.c  bonus/srcs/parser/range_check_elem_bonus.c  bonus/srcs/parser/valid_atof_atoi_bonus.c  bonus/srcs/parser/valid_rgb_normaliser_bonus.c  bonus/srcs/parser/parser_utils_bonus.c  bonus/srcs/render/checkerboard_bonus.c  bonus/srcs/render/checkerboard_utils_bonus.c  bonus/srcs/render/ray_bonus.c  bonus/srcs/render/rendering_bonus.c  bonus/srcs/render/selecting_bonus.c  bonus/srcs/render/shading_bonus.c  bonus/srcs/render/shading_utils_bonus.c  bonus/srcs/render/shadowing_bonus.c

BONUS_OBJS = ${BONUS_SRCS:.c=.o}

CC = gcc

RM = rm -f

CFLAGS = -Wall -Wextra -Werror -Imandatory/includes -Ibonus/includes -I${MLX_PATH}

MLX_FLAGS = -L${MLX_PATH} -lmlx -L/usr/lib -Imlx -lXext -lX11 -lm -lz

MLX_PATH = ./mlx

MLX_NAME = libmlx.a

MLX = ${MLX_PATH}/${MLX_NAME}

LIBFT_PATH = ./libft

LIBFT_NAME = libft.a

LIBFT = ${LIBFT_PATH}/${LIBFT_NAME}

NAME = miniRT

NAME_BONUS = miniRT_bonus

%.o: %.c
	@$(CC) ${CFLAGS} -I/usr/include -Ilibft -c $< -o $@

all: ${NAME}

${LIBFT}:
		make -sC ${LIBFT_PATH}
${MLX} :
		make -sC ${MLX_PATH}

$(NAME):  ${OBJS} ${LIBFT}  ${MLX} 
	@$(CC) ${CFLAGS} ${OBJS}  ${MLX_FLAGS} -L${LIBFT_PATH} -lft -Ilibft -o $(NAME)
	@echo "Build success!!!!!!!!"

$(NAME_BONUS):  ${BONUS_OBJS} ${LIBFT}  ${MLX} 
	@$(CC) ${CFLAGS} ${BONUS_OBJS}  ${MLX_FLAGS} -L${LIBFT_PATH} -lft -Ilibft -o $(NAME_BONUS)
	@echo "Build success!!!!!!!!"

bonus: ${NAME_BONUS}

clean:
		make -sC ${MLX_PATH} clean
		make -sC ${LIBFT_PATH} clean
		rm -rf ${OBJS}
		rm -rf ${BONUS_OBJS}

fclean:  clean
		make -sC ${LIBFT_PATH} fclean
		rm -rf ${NAME}
		rm -rf ${NAME_BONUS}

re:  fclean all