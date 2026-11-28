/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_key(t_keys *k, int key, int value)
{
	if (key == KEY_W)
		k->w = value;
	else if (key == KEY_A)
		k->a = value;
	else if (key == KEY_S)
		k->s = value;
	else if (key == KEY_D)
		k->d = value;
	else if (key == KEY_LEFT)
		k->left = value;
	else if (key == KEY_RIGHT)
		k->right = value;
}

int	key_press(int key, t_game *g)
{
	if (key == KEY_ESC)
		close_game(g);
	set_key(&g->keys, key, 1);
	return (0);
}

int	key_release(int key, t_game *g)
{
	set_key(&g->keys, key, 0);
	return (0);
}

int	focus_out(t_game *g)
{
	g->keys.w = 0;
	g->keys.a = 0;
	g->keys.s = 0;
	g->keys.d = 0;
	g->keys.left = 0;
	g->keys.right = 0;
	return (0);
}

int	close_game(t_game *g)
{
	cleanup(g);
	exit(0);
	return (0);
}
