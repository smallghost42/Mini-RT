/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/07 20:49:52 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/06 09:12:38 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	init_bump(t_scene *scene)
{
	int				status;
	static char*	texture = "texture.xpm";

	status = 0;
	scene->bump = 0;
	scene->w_image = 0;
	scene->h_image = 0;
	scene->bump_image = NULL;
	status = open(texture, O_RDONLY);
	if (status == -1)
	{
		perror("Bump map warning: ");
		return (1);
	}
	scene->bump_image = mlx_xpm_file_to_image(scene->mlx, texture, &scene->w_image, &scene->h_image);
	return (0);
}

int	init_mlx(t_scene *scene)
{
	int	*_bpp;
	int	*_line_length;
	int	*_endian;

	scene->mlx = mlx_init();
	if (!scene->mlx)
		return (1);
	scene->win = mlx_new_window(scene->mlx, WIN_WIDTH, WIN_HEIGHT, "MINIRT");
	scene->img = mlx_new_image(scene->mlx, WIN_WIDTH, WIN_HEIGHT);
	_bpp = &(scene->bpp);
	_endian = &(scene->endian);
	_line_length = &(scene->line_length);
	scene->addr = mlx_get_data_addr(scene->img, _bpp, _line_length, _endian);
	init_bump(scene);
	return (0);
}

int	count_light(t_light *light)
{
	t_light	*light_next;
	int		count;

	if (!light)
		return (0);
	count = 1;
	light_next = light->next;
	while (light_next)
	{
		light_next = light_next->next;
		count++;
	}
	return (count);
}

int	add_data(int argc, char **argv, t_scene *scene)
{
	t_data	*data;
	int		parse_error;

	data = malloc(sizeof(t_data));
	if (!data)
		exit(EXIT_FAILURE);
	parse_error = parse_file(argv[1], data);
	if (parse_error)
	{
		if (data)
			free_scene_data(data);
		exit(EXIT_FAILURE);
	}
	scene->data = data;
	scene->reverse = 1;
	scene->select_camera = 1;
	scene->select_light = 0;
	scene->texture = 0;
	scene->light_nb = count_light(scene->data->light);
	scene->hit_pt = init_hit_pt();
	scene->selected_obj = init_selected_obj();
	return (0);
}

int	main(int argc, char **argv)
{
	t_scene	scene;

	if (argc != 2)
	{
		ft_putstr_fd("Error: invalid number of argument!\n", 2);
		exit(EXIT_FAILURE);
	}
	add_data(argc, argv, &scene);
	init_mlx(&scene);
	render_scene(&scene);
	print_direction();
	mlx_put_image_to_window(scene.mlx, scene.win, scene.img, 0, 0);
	run_hook_cycle(scene);
	return (0);
}
