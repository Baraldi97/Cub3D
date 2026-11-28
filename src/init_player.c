/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_spawn(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static void	set_vectors(t_player *p, double dx, double dy)
{
	p->dir_x = dx;
	p->dir_y = dy;
	p->plane_x = -dy * FOV_PLANE;
	p->plane_y = dx * FOV_PLANE;
}

static void	set_direction(t_player *p, char c)
{
	if (c == 'N')
		set_vectors(p, 0, -1);
	else if (c == 'S')
		set_vectors(p, 0, 1);
	else if (c == 'E')
		set_vectors(p, 1, 0);
	else if (c == 'W')
		set_vectors(p, -1, 0);
}

void	init_player(t_game *g)
{
	int	y;
	int	x;

	y = 0;
	while (g->map.grid[y])
	{
		x = 0;
		while (g->map.grid[y][x])
		{
			if (is_spawn(g->map.grid[y][x]))
			{
				g->player.pos_x = x + 0.5;
				g->player.pos_y = y + 0.5;
				set_direction(&g->player, g->map.grid[y][x]);
				g->map.grid[y][x] = '0';
				return ;
			}
			x++;
		}
		y++;
	}
}
