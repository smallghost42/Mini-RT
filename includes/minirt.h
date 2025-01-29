/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 22:48:54 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/29 16:45:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INCLUDE_H

# define INCLUDE_H

# define WIN_WIDTH 720

# define WIN_HEIGHT 480

// # define WIN_WIDTH 1366

// # define WIN_HEIGHT 768

// # define WIN_WIDTH 1920

// # define WIN_HEIGHT 1080

# define PI 3.14162

# define COLOR 10523517

// # define EPSILON 0.000001

#define EPSILON 1e-4

#define THETA 10

#define DELTA 1

# include "clib.h"

# include "vector.h"

# include "ray.h"

# include "utils.h"

# include "parser.h"

typedef struct s_hit_pt
{
    t_shape *shape;
    int     type; //0, 1, 2
	t_vec3	pt;
    t_vec3  normal_vec;
    double   distance;
} t_hit_pt;

typedef struct s_scene
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			*offset;
	int			bpp;
	int			line_length;
	int			endian;
	int			light_nb;
	int			select_camera;
	int			select_light;
	int			reverse;
	int			texture;
	t_data		*data;
	t_shape		*selected_obj;
	t_hit_pt	*hit_pt;
}	t_scene;

int		render_scene(t_scene *scene);
void	reset_img(t_scene *scene);
double	get_object_distance(t_data* data, t_ray ray, t_shape** visible_object);

//shape
t_vec3  ray_intersection_pt(t_ray ray, double distance);
t_vec3  pt_to_lightvec(t_light  *light, t_ray ray, t_hit_pt *hit_pt);
int		get_shade_lighting(t_data *data, t_ray ray, t_hit_pt *hit_pt, double sh_coef);

//sphere
double   sphere_ray_hit_distance(t_ray ray, t_vec3 center, double radius);
t_vec3  sphere_normal_vec(t_ray ray, double distance, t_sphere* sphere);

//plane
double	plane_ray_hit_distance(t_ray ray, t_vec3 plane_pt, t_vec3 plane_normal);
t_vec3	plane_normal_vec(t_plane* plane, t_light *light);

//cylinder
t_vec3  cylinder_normal_vec(t_ray ray, t_cylinder* cylinder, double distance, t_light *light);
double   cylinder_ray_hit_distance(t_ray ray, t_cylinder* cylinder);

//cone 
double  cone_ray_hit_distance(t_ray ray, t_cone* cone);
t_vec3  cone_normal_vec(t_ray ray, t_cone *cone, double distance, t_light *light);

//shadow
int is_obj_shadowed(t_data* data, t_ray ray, t_hit_pt** hit_pt);

//selecting
void	select_object(int x, int y, t_scene *scene);
t_ray	visibility_ray(t_data* data, int coord[2]);
double	get_object_distance(t_data* data, t_ray ray, t_shape** visible_object);
double	get_cylinder_distance(t_cylinder* cylinder, t_ray ray, t_shape** visible_object);
double	get_plane_distance(t_plane* plane, t_ray ray, t_shape** visible_object);
double	get_sphere_distance(t_sphere* sphere, t_ray ray, t_shape** visible_object);

//transformation
double   to_rad_angle(double angle);
t_vec3  rotate_x(t_vec3 u, double angle);
t_vec3  rotate_y(t_vec3 u, double angle);
t_vec3  rotate_z(t_vec3 u, double angle);
t_vec3  translate_x(t_vec3 u, double k);
t_vec3  translate_y(t_vec3 u, double k);
t_vec3  translate_z(t_vec3 u, double k);


//init var
t_shape*	init_selected_obj();
t_hit_pt*	init_hit_pt();
void        free_hit_pt(t_hit_pt* hit_pt);

//ray
t_vec3  get_ray_direction(double coord[2], t_camera *camera);
t_ray	visibility_ray(t_data* data, int coord[2]);

//color
int		join_color(t_color color);
t_color	split_color(int color);
t_color	color_scalar_mult(t_color color, double k);
t_color create_color(int r, int g, int b);

//mlx
int	apply_resize(t_scene *scene, int keycode);
void    print_data(t_data *data);

//multispot
int	get_multi_shade(t_scene *scene, t_ray ray, t_hit_pt **hit_pt, double sh_coef);
void	update_hit_pt(t_hit_pt** hit_pt, double distance, t_ray ray, t_light *light);

//checkerboard
t_color pattern_color(int width, int height, t_hit_pt *hit_pt);

//007
double   get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec);
double   get_shiness(t_vec3 lightvec, t_vec3 normal_vec, t_ray ray, int type);
t_color get_hit_pt_color(t_hit_pt* hit_pt);
t_color join_shade_color(t_data *data, t_hit_pt *hit_pt, double shiness, double brightness);
t_color sum_color(t_color c, t_color d);

#endif