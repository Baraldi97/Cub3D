/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_window(t_game *g)
{
	t_img	*fb;

	g->mlx = mlx_init();
	if (!g->mlx)
		exit_error(g, "falha no mlx_init (existe um display grafico?)");
	g->win = mlx_new_window(g->mlx, WIN_W, WIN_H, "cub3D");
	if (!g->win)
		exit_error(g, "falha ao criar a janela");
	fb = &g->frame_buffer;
	fb->img_ptr = mlx_new_image(g->mlx, WIN_W, WIN_H);
	if (!fb->img_ptr)
		exit_error(g, "falha ao criar o buffer de imagem");
	fb->data_addr = mlx_get_data_addr(fb->img_ptr, &fb->bpp,
			&fb->line_len, &fb->endian);
	fb->width = WIN_W;
	fb->height = WIN_H;
}

static void	load_one(t_game *g, t_img *tex, char *path)
{
	if (!path)
		exit_error(g, "caminho de textura ausente");
	tex->img_ptr = mlx_xpm_file_to_image(g->mlx, path,
			&tex->width, &tex->height);
	if (!tex->img_ptr)
		exit_error(g, "nao foi possivel carregar uma textura .xpm");
	tex->data_addr = mlx_get_data_addr(tex->img_ptr, &tex->bpp,
			&tex->line_len, &tex->endian);
}

void	load_textures(t_game *g)
{
	load_one(g, &g->textures[TEX_NO], g->map.no_path);
	load_one(g, &g->textures[TEX_SO], g->map.so_path);
	load_one(g, &g->textures[TEX_WE], g->map.we_path);
	load_one(g, &g->textures[TEX_EA], g->map.ea_path);
}
