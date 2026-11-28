/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

int	game_loop(t_game *g)
{
	double	now;
	double	dt;

	now = get_time();
	dt = now - g->last_time;
	g->last_time = now;
	if (dt > 0.1)
		dt = 0.1;
	update_player(g, dt);
	render_frame(g);
	mlx_put_image_to_window(g->mlx, g->win, g->frame_buffer.img_ptr, 0, 0);
	return (0);
}
