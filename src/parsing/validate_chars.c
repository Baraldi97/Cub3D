/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_chars.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "error_utils.h"

static int	is_valid_char(char c)
{
	return (c != '\0' && ft_strchr(MAP_CHARS, c) != NULL);
}

int	validate_map_chars(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	while (data->grid[y])
	{
		x = 0;
		while (data->grid[y][x])
		{
			if (!is_valid_char(data->grid[y][x]))
			{
				print_error("Invalid character in map");
				return (-1);
			}
			x++;
		}
		y++;
	}
	return (0);
}
