/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "error_utils.h"

/* E = 0, N = PI/2, W = PI, S = 3PI/2 (eixo y da tela aponta pra baixo) */
static double	char_to_angle(char c)
{
	if (c == 'N')
		return (PI / 2);
	if (c == 'W')
		return (PI);
	if (c == 'S')
		return (3 * PI / 2);
	return (0.0);
}

static void	scan_row(t_data *data, int y, int *count)
{
	int		x;
	char	c;

	x = 0;
	while (data->grid[y][x])
	{
		c = data->grid[y][x];
		if (ft_strchr(SPAWN, c))
		{
			(*count)++;
			data->player.x = x;
			data->player.y = y;
			data->player.dir = c;
			data->player.angle = char_to_angle(c);
		}
		x++;
	}
}

int	find_player(t_data *data)
{
	int	y;
	int	count;

	y = 0;
	count = 0;
	while (data->grid[y])
	{
		scan_row(data, y, &count);
		y++;
	}
	if (count != 1)
	{
		print_error("Map must contain exactly one player spawn");
		return (-1);
	}
	return (0);
}
