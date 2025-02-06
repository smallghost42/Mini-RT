/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 22:48:54 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/06 15:34:45 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_BONUS_H

# define MINIRT_BONUS_H

# define WIN_WIDTH 720

# define WIN_HEIGHT 480

# define PI 3.141592

# define COLOR 10523517

# define SHADOW_COEF 0.01

# define EPSILON 1e-4

# define THETA 10

# define DELTA 1

# include "clib_bonus.h"
# include "parser_bonus.h"
# include "ray_bonus.h"
# include "vector_bonus.h"

typedef struct s_hit_pt
{
	t_shape		*shape;
	t_vec3		pt;
	t_vec3		normal_vec;
	double		distance;
}				t_hit_pt;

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
	int			bump;
	int			w_image;
	int			h_image;
	void		*bump_image;
	t_data		*data;
	t_shape		*selected_obj;
	t_hit_pt	*hit_pt;
}				t_scene;

/*ray*/
t_ray			ray_create(t_vec3 origin, t_vec3 direction);
t_vec3			ray_intersection_pt(t_ray ray, double distance);
t_ray			visibility_ray(t_data *data, int coord[2]);
t_vec3			pt_to_lightvec(t_light *light, t_ray ray, t_hit_pt *hit_pt);

/*render*/
int				render_scene(t_scene *scene);
void			select_object(int x, int y, t_scene *scene);
int				obj_is_shadowed(t_data *data, t_ray ray, double distance,
					t_shape *s);

/*shading*/
t_color			sum_color(t_color c, t_color d);
double			get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec);
double			get_shiness(t_vec3 lightvec, t_vec3 normal_vec, t_ray ray);
int				get_object_color(t_scene *scene, t_ray ray, t_hit_pt **hit_pt);
double			get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec);
double			get_shiness(t_vec3 lightvec, t_vec3 normal_vec, t_ray ray);
t_color			add_ambient_light(t_ambient_lightning *ambient_light,
					t_color obj_color);
t_color			add_diffuse_light(t_light *light, t_color obj_color,
					double brightness);
t_color			add_specular_light(t_light *light, double shiness);

/*color*/
t_color			color_scalar_mult(t_color color, double k);
int				join_color(t_color color);
t_color			create_color(int r, int g, int b);
t_color			split_color(int color);
t_color			get_default_color(t_shape *shape);

/*shapes*/
double			get_object_distance(t_data *data, t_ray ray,
					t_shape **visible_object);
double			plane_ray_hit_distance(t_ray ray, t_vec3 plane_pt,
					t_vec3 plane_normal);
t_vec3			plane_normal_vec(t_plane *plane, t_light *light);
double			get_cylinder_distance(t_cylinder *cylinder, t_ray ray,
					t_shape **visible_object);
double			cylinder_ray_hit_distance(t_ray ray, t_cylinder *cylinder);
t_vec3			cylinder_normal_vec(t_ray ray, t_cylinder *cylinder,
					double distance, t_light *light);
double			sphere_ray_hit_distance(t_ray ray, t_vec3 center,
					double radius);
t_vec3			sphere_normal_vec(t_ray ray, double distance, t_sphere *sphere);
double			cone_ray_hit_distance(t_ray ray, t_cone *cone);
t_vec3			cone_normal_vec(t_ray ray, t_cone *cone, double distance,
					t_light *light);

/*hooks*/
int				on_destroy(t_scene *scene);
int				mouse_hook(int button, int x, int y, void *param);
int				on_keydown(int keycode, t_scene *scene);
int				click_light(t_scene *scene);
int				camera_selected(t_scene *scene);
int				translate_camera(t_scene *scene, t_vec3 (*f)(t_vec3, double),
					double param);
int				rotate_camera(t_scene *scene, t_vec3 (*f)(t_vec3, double),
					double param);
int				translate_shape(t_scene *scene, t_vec3 (*f)(t_vec3, double),
					double param);
int				rotate_shape(t_scene *scene, t_vec3 (*f)(t_vec3, double),
					double param);
void			apply_translation(t_scene *scene, int keycode);
int				apply_rotation(t_scene *scene, int keycode);
int				apply_resize(t_scene *scene, int keycode);
int				translate_light(t_scene *scene, t_vec3 (*f)(t_vec3, double),
					double param);
int				change_texture(t_scene *scene);
int				apply_bump(t_scene *scene);

/*image_plane*/
double			get_x_projected(int x, int fov);
double			get_y_projected(int y, int fov);

/*mlx*/
void			my_mlx_pixel_put(t_scene *scene, double x, double y, int color);
void			reset_img(t_scene *scene);
void			run_hook_cycle(t_scene scene);
void			print_direction(void);

/*transformation*/
double			to_rad_angle(double angle);
t_vec3			rotate_x(t_vec3 u, double angle);
t_vec3			rotate_y(t_vec3 u, double angle);
t_vec3			rotate_z(t_vec3 u, double angle);
t_vec3			translate_x(t_vec3 u, double k);
t_vec3			translate_y(t_vec3 u, double k);
t_vec3			translate_z(t_vec3 u, double k);

/*vector*/
double			vec3_norm(t_vec3 vector);
double			vec3_dot_product(t_vec3 u, t_vec3 v);
t_vec3			vec3_add(t_vec3 u, t_vec3 v);
t_vec3			vec3_normalize(t_vec3 vector);
t_vec3			vec3_substract(t_vec3 u, t_vec3 v);
t_vec3			vec3_scalar_mult(t_vec3 u, double k);
t_vec3			vec3_cross_product(t_vec3 u, t_vec3 v);
t_vec3			vec3_create(double x, double y, double z);

/*init_var*/
t_shape			*init_selected_obj(void);
t_hit_pt		*init_hit_pt(void);
void			init_visible_obj(t_shape **visible_obj);
void			update_hit_pt(t_scene *scene, t_hit_pt **hit_pt, t_ray ray,
					t_light *light);
void			free_hit_pt(t_hit_pt *hit_pt);

/*checkerboard*/
t_color			pattern_color(t_scene *scene, int width, int height,
					t_hit_pt *hit_pt);
int				uv_pattern_at(int width, int height, double u, double v);
int				pl_uv_pattern_at(int width, int height, t_hit_pt *hit_pt,
					t_plane *plane);
t_color			pl_pattern_color(int width, int height, t_hit_pt *hit_pt);
t_color			cy_pattern_color(int width, int height, t_hit_pt *hit_pt);
t_color			co_pattern_color(int width, int height, t_hit_pt *hit_pt);

/*bump*/
t_color			get_color_at(t_scene *scene, int x, int y);
t_color			sp_texture_color(t_scene *scene, t_hit_pt *hit_pt);
t_vec3			sp_bump_normal_vec(t_scene *scene, t_ray ray, double distance);

#endif