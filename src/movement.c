/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	margin_of(double d)
{
	if (d > 0)
		return (MARGIN);
	if (d < 0)
		return (-MARGIN);
	return (0);
}

static void	try_move(t_game *g, double dx, double dy)
{
	t_player	*p;

	p = &g->player;
	if (!is_wall(g, p->pos_x + dx + margin_of(dx), p->pos_y))
		p->pos_x += dx;
	if (!is_wall(g, p->pos_x, p->pos_y + dy + margin_of(dy)))
		p->pos_y += dy;
}

static void	rotate(t_player *p, double angle)
{
	double	old;
	double	c;
	double	s;

	c = cos(angle);
	s = sin(angle);
	old = p->dir_x;
	p->dir_x = p->dir_x * c - p->dir_y * s;
	p->dir_y = old * s + p->dir_y * c;
	old = p->plane_x;
	p->plane_x = p->plane_x * c - p->plane_y * s;
	p->plane_y = old * s + p->plane_y * c;
}

void	update_player(t_game *g, double dt)
{
	t_player	*p;
	double		sp;

	p = &g->player;
	sp = MOVE_SPEED * dt;
	if (g->keys.w)
		try_move(g, p->dir_x * sp, p->dir_y * sp);
	if (g->keys.s)
		try_move(g, -p->dir_x * sp, -p->dir_y * sp);
	if (g->keys.d)
		try_move(g, -p->dir_y * sp, p->dir_x * sp);
	if (g->keys.a)
		try_move(g, p->dir_y * sp, -p->dir_x * sp);
	if (g->keys.right)
		rotate(p, ROT_SPEED * dt);
	if (g->keys.left)
		rotate(p, -ROT_SPEED * dt);
}
