/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static t_img	*pick_texture(t_game *g, t_ray *r)
{
	if (r->side == 0 && r->dir_x > 0)
		return (&g->textures[TEX_EA]);
	if (r->side == 0)
		return (&g->textures[TEX_WE]);
	if (r->dir_y > 0)
		return (&g->textures[TEX_SO]);
	return (&g->textures[TEX_NO]);
}

static int	calc_tex_x(t_game *g, t_ray *r, t_img *tex)
{
	double	wall_x;
	int		tex_x;

	if (r->side == 0)
		wall_x = g->player.pos_y + r->perp_dist * r->dir_y;
	else
		wall_x = g->player.pos_x + r->perp_dist * r->dir_x;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * tex->width);
	if ((r->side == 0 && r->dir_x < 0) || (r->side == 1 && r->dir_y > 0))
		tex_x = tex->width - tex_x - 1;
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= tex->width)
		tex_x = tex->width - 1;
	return (tex_x);
}

static void	setup_column(t_game *g, t_ray *r, t_column *c)
{
	c->tex = pick_texture(g, r);
	c->tex_x = calc_tex_x(g, r, c->tex);
	c->line_h = (int)(WIN_H / r->perp_dist);
	if (c->line_h < 1)
		c->line_h = 1;
	c->start = WIN_H / 2 - c->line_h / 2;
	if (c->start < 0)
		c->start = 0;
	c->end = WIN_H / 2 + c->line_h / 2;
	if (c->end >= WIN_H)
		c->end = WIN_H - 1;
	c->tex_step = (double)c->tex->height / c->line_h;
	c->tex_pos = (c->start - WIN_H / 2 + c->line_h / 2) * c->tex_step;
}

void	draw_wall_column(t_game *g, t_ray *r, int x)
{
	t_column	c;
	int			y;
	int			tex_y;
	int			color;

	setup_column(g, r, &c);
	y = c.start;
	while (y <= c.end)
	{
		tex_y = (int)c.tex_pos;
		if (tex_y >= c.tex->height)
			tex_y = c.tex->height - 1;
		c.tex_pos += c.tex_step;
		color = get_tex_color(c.tex, c.tex_x, tex_y);
		put_pixel(&g->frame_buffer, x, y, color);
		y++;
	}
}
