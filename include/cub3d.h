/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <unistd.h>
# include <math.h>
# include <sys/time.h>
# include "mlx.h"

/* ---------- Janela e jogabilidade ---------- */
# define WIN_W 1280
# define WIN_H 720
# define MOVE_SPEED 3.0
# define ROT_SPEED 2.5
# define MARGIN 0.2
# define FOV_PLANE 0.66

/* ---------- Teclas (X11 / Linux) ---------- */
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

/* ---------- Indices das texturas ---------- */
# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3

typedef struct s_img
{
	void	*img_ptr;
	char	*data_addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
	char	*no_path;
	char	*so_path;
	char	*we_path;
	char	*ea_path;
	int		floor_color;
	int		ceiling_color;
}	t_map;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_ray
{
	double	camera_x;
	double	dir_x;
	double	dir_y;
	int		map_x;
	int		map_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	int		step_x;
	int		step_y;
	int		side;
	double	perp_dist;
}	t_ray;

typedef struct s_column
{
	t_img	*tex;
	int		tex_x;
	int		line_h;
	int		start;
	int		end;
	double	tex_step;
	double	tex_pos;
}	t_column;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame_buffer;
	t_img		textures[4];
	t_player	player;
	t_map		map;
	t_keys		keys;
	double		last_time;
}	t_game;

/* ---------- Parte da Barbara (parsing) ---------- */
int		parse_scene(char *path, t_map *map);

/* ---------- init ---------- */
void	init_window(t_game *g);
void	load_textures(t_game *g);
void	init_player(t_game *g);

/* ---------- loop e eventos ---------- */
int		game_loop(t_game *g);
double	get_time(void);
int		key_press(int key, t_game *g);
int		key_release(int key, t_game *g);
int		focus_out(t_game *g);
int		close_game(t_game *g);
void	update_player(t_game *g, double dt);

/* ---------- renderizacao ---------- */
void	render_frame(t_game *g);
void	init_ray(t_game *g, t_ray *r, int x);
void	run_dda(t_game *g, t_ray *r);
void	draw_wall_column(t_game *g, t_ray *r, int x);

/* ---------- utilitarios ---------- */
void	put_pixel(t_img *img, int x, int y, int color);
int		get_tex_color(t_img *tex, int x, int y);
int		is_wall_cell(t_game *g, int x, int y);
int		is_wall(t_game *g, double x, double y);

/* ---------- saida limpa ---------- */
void	print_error(char *msg);
void	exit_error(t_game *g, char *msg);
void	cleanup(t_game *g);
void	free_map(t_map *map);

#endif
