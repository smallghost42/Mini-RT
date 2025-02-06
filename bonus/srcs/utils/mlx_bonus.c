/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/08 14:45:47 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/06 09:11:44 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

void	my_mlx_pixel_put(t_scene *scene, double x, double y, int color)
{
	int		_x;
	int		_y;
	int		pixel_offset;
	char	*dst;

	_x = round(x);
	_y = round(y);
	if (_x >= 0 && _x < WIN_WIDTH)
	{
		if (_y >= 0 && _y < WIN_HEIGHT)
		{
			pixel_offset = _y * scene->line_length + _x * scene->bpp / 8;
			dst = scene->addr + pixel_offset;
			*(unsigned int *)dst = color;
		}
	}
}

void	reset_img(t_scene *scene)
{
	int	*bpp;
	int	*line_length;
	int	*endian;

	mlx_destroy_image(scene->mlx, scene->img);
	scene->img = mlx_new_image(scene->mlx, WIN_WIDTH, WIN_HEIGHT);
	bpp = &(scene->bpp);
	line_length = &(scene->line_length);
	endian = &(scene->endian);
	scene->addr = mlx_get_data_addr(scene->img, bpp, line_length, endian);
	render_scene(scene);
	mlx_put_image_to_window(scene->mlx, scene->win, scene->img, 0, 0);
}

int	on_destroy(t_scene *scene)
{
	free_hit_pt(scene->hit_pt);
	free(scene->selected_obj);
	if (scene->data)
		free_scene_data(scene->data);
	if (scene->bump_image)
		mlx_destroy_image(scene->mlx, scene->bump_image);
	mlx_destroy_image(scene->mlx, scene->img);
	mlx_destroy_window(scene->mlx, scene->win);
	mlx_destroy_display(scene->mlx);
	free(scene->mlx);
	exit(EXIT_SUCCESS);
}

void	run_hook_cycle(t_scene scene)
{
	mlx_mouse_hook(scene.win, mouse_hook, &scene);
	mlx_hook(scene.win, 2, 1L << 0, on_keydown, &scene);
	mlx_hook(scene.win, 17, 0L, on_destroy, &scene);
	mlx_loop(scene.mlx);
}

void	print_direction(void)
{
	printf("--------------------------");
	printf("axis orientation--------------------------\n");
	printf("-x to x: from left to right\n");
	printf("-y to y: from top to bottom\n");
	printf("-z to z: from the screen to the user\n\n");
	printf("--------------------------");
	printf("basic command-----------------------------\n");
	printf("to select an object, just right click on it\n");
	printf("use the arrow key to move the object/camera/light up, down");
	printf(", left, right\nuse x to rotate around x axis.\n");
	printf("use y to rotate around y axis.\n");
	printf("use z to rotate around z axis.\n");
	printf("use h to resize the object height (cylinder).\n");
	printf("use w to resize the object radius (sphere, cylinder).\n");
	printf("use t to apply checkerboard to selected object\n");
	printf("to revert the movement press r.\n");
	printf("to select the camera, press c.\n");
	printf("to select the light, press l.\n");
}
