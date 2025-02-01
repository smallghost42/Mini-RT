rendering

int render_scene(t_scene *scene);


selecting

void	select_object(int x, int y, t_scene *scene);

shadowing

int is_obj_shadowed(t_data* data, t_ray ray, t_hit_pt** hit_pt);


ray

t_vec3  get_ray_direction(double coord[2], t_camera *camera);
t_ray	visibility_ray(t_data* data, int coord[2]);

distance

double	get_object_distance(t_data* data, t_ray ray, t_shape** visible_object);

cylinder

t_vec3  cylinder_normal_vec(t_ray ray, t_cylinder* cylinder, double distance, t_light *light);
double   cylinder_ray_hit_distance(t_ray ray, t_cylinder* cylinder);

plane

double	plane_ray_hit_distance(t_ray ray, t_vec3 plane_pt, t_vec3 plane_normal);
t_vec3	plane_normal_vec(t_plane* plane, t_light *light);

sphere
double   sphere_ray_hit_distance(t_ray ray, t_vec3 center, double radius);
t_vec3  sphere_normal_vec(t_ray ray, double distance, t_sphere* sphere);

shading
int get_shade_lighting(t_data *data, t_ray ray, t_hit_pt *hit_pt, double sh_coef);

shading_utils
t_vec3  pt_to_lightvec(t_light  *light, t_ray ray, t_hit_pt *hit_pt);
double   get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec);
double   get_shiness(t_vec3 lightvec, t_vec3 normal_vec, t_ray ray);
t_color get_hit_pt_color(t_hit_pt* hit_pt);

color
t_color	split_color(int color);
int	join_color(t_color color);
t_color	color_scalar_mult(t_color color, double k);

hooks0
int apply_rotation(t_scene* scene, int keycode);
void	apply_translation(t_scene *scene, int keycode);
int	click_light(t_scene *scene);
int	on_keydown(int keycode, t_scene *scene);
int mouse_hook(int button, int x, int y, void *param);

hooks1
int camera_selected(t_scene *scene);
int	translate_camera(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param);
int	rotate_camera(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param);
int translate_shape(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param);
int rotate_shape(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param);

hooks2
int	apply_resize(t_scene *scene, int keycode);

image_plane
double   get_x_projected(int x, int fov);
double get_y_projected(int y, int fov);

init_var
t_shape*	init_selected_obj();
t_hit_pt*	init_hit_pt();
void	free_hit_pt(t_hit_pt* hit_pt);
void	update_hit_pt(t_hit_pt** hit_pt, double distance, t_ray ray, t_light *light);
void	init_visible_obj(t_shape** visible_obj);

mlx
void	print_direction();
void	run_hook_cycle(t_scene scene);
int	on_destroy(t_scene *scene);
void	reset_img(t_scene *scene);
void	my_mlx_pixel_put(t_scene *scene, double x, double y, int color);

rotation
double   to_rad_angle(double angle);
t_vec3  rotate_x(t_vec3 u, double angle);
t_vec3  rotate_y(t_vec3 u, double angle);
t_vec3  rotate_z(t_vec3 u, double angle);

translation
t_vec3  translate_x(t_vec3  u, double k);
t_vec3  translate_y(t_vec3  u, double k);
t_vec3  translate_z(t_vec3  u, double k);

vector0
t_vec3  vec3_create(double x, double y, double z);
double  vec3_norm(t_vec3 vector);
t_vec3  vec3_normalize(t_vec3 vector);
double  vec3_dot_product(t_vec3 u, t_vec3 v);
t_vec3	vec3_cross_product(t_vec3 u, t_vec3 v);

vector1
t_vec3  vec3_add(t_vec3 u, t_vec3 v);
t_vec3  vec3_substract(t_vec3 u, t_vec3 v);
t_vec3  vec3_scalar_mult(t_vec3 u, double k);