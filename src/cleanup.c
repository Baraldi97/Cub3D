/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_map(t_map *map)
{
	int	i;

	if (map->grid)
	{
		i = 0;
		while (map->grid[i])
			free(map->grid[i++]);
		free(map->grid);
		map->grid = NULL;
	}
	free(map->no_path);
	free(map->so_path);
	free(map->we_path);
	free(map->ea_path);
	map->no_path = NULL;
	map->so_path = NULL;
	map->we_path = NULL;
	map->ea_path = NULL;
}

void	cleanup(t_game *g)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (g->textures[i].img_ptr)
			mlx_destroy_image(g->mlx, g->textures[i].img_ptr);
		i++;
	}
	if (g->frame_buffer.img_ptr)
		mlx_destroy_image(g->mlx, g->frame_buffer.img_ptr);
	if (g->win)
		mlx_destroy_window(g->mlx, g->win);
	if (g->mlx)
	{
		mlx_destroy_display(g->mlx);
		free(g->mlx);
	}
	free_map(&g->map);
}

void	exit_error(t_game *g, char *msg)
{
	print_error(msg);
	cleanup(g);
	exit(1);
}
