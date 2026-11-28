/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_step(t_player *p, t_ray *r)
{
	r->step_x = 1;
	r->side_x = (r->map_x + 1.0 - p->pos_x) * r->delta_x;
	if (r->dir_x < 0)
	{
		r->step_x = -1;
		r->side_x = (p->pos_x - r->map_x) * r->delta_x;
	}
	r->step_y = 1;
	r->side_y = (r->map_y + 1.0 - p->pos_y) * r->delta_y;
	if (r->dir_y < 0)
	{
		r->step_y = -1;
		r->side_y = (p->pos_y - r->map_y) * r->delta_y;
	}
}

void	init_ray(t_game *g, t_ray *r, int x)
{
	t_player	*p;

	p = &g->player;
	r->camera_x = 2.0 * x / (double)WIN_W - 1.0;
	r->dir_x = p->dir_x + p->plane_x * r->camera_x;
	r->dir_y = p->dir_y + p->plane_y * r->camera_x;
	r->map_x = (int)p->pos_x;
	r->map_y = (int)p->pos_y;
	r->delta_x = 1e30;
	if (r->dir_x != 0)
		r->delta_x = fabs(1.0 / r->dir_x);
	r->delta_y = 1e30;
	if (r->dir_y != 0)
		r->delta_y = fabs(1.0 / r->dir_y);
	init_step(p, r);
}

void	run_dda(t_game *g, t_ray *r)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (r->side_x < r->side_y)
		{
			r->side_x += r->delta_x;
			r->map_x += r->step_x;
			r->side = 0;
		}
		else
		{
			r->side_y += r->delta_y;
			r->map_y += r->step_y;
			r->side = 1;
		}
		hit = is_wall_cell(g, r->map_x, r->map_y);
	}
	if (r->side == 0)
		r->perp_dist = r->side_x - r->delta_x;
	else
		r->perp_dist = r->side_y - r->delta_y;
	if (r->perp_dist < 0.0001)
		r->perp_dist = 0.0001;
}
