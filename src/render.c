/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_background(t_game *g)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < WIN_H)
	{
		color = g->map.ceiling_color;
		if (y >= WIN_H / 2)
			color = g->map.floor_color;
		x = 0;
		while (x < WIN_W)
		{
			put_pixel(&g->frame_buffer, x, y, color);
			x++;
		}
		y++;
	}
}

void	render_frame(t_game *g)
{
	t_ray	ray;
	int		x;

	draw_background(g);
	x = 0;
	while (x < WIN_W)
	{
		init_ray(g, &ray, x);
		run_dda(g, &ray);
		draw_wall_column(g, &ray, x);
		x++;
	}
}
