/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	map_height(char **grid)
{
	int	h;

	h = 0;
	while (grid && grid[h])
		h++;
	return (h);
}

int	map_width(char **grid, int height)
{
	int	y;
	int	w;
	int	len;

	y = 0;
	w = 0;
	while (y < height)
	{
		len = ft_strlen(grid[y]);
		if (len > w)
			w = len;
		y++;
	}
	return (w);
}

/* grade height x width zerada e NULL-terminated */
char	**alloc_grid(int height, int width)
{
	char	**grid;
	int		y;

	grid = ft_calloc(height + 1, sizeof(char *));
	if (!grid)
		return (NULL);
	y = 0;
	while (y < height)
	{
		grid[y] = ft_calloc(width + 1, sizeof(char));
		if (!grid[y])
		{
			free_grid(grid);
			return (NULL);
		}
		y++;
	}
	return (grid);
}

void	free_grid(char **grid)
{
	int	i;

	if (!grid)
		return ;
	i = 0;
	while (grid[i])
	{
		free(grid[i]);
		i++;
	}
	free(grid);
}
