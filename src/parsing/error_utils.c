/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "error_utils.h"

void	print_error(char *msg)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
}

void	free_data(t_data *data)
{
	int	i;

	if (data->tex.no)
		free(data->tex.no);
	if (data->tex.so)
		free(data->tex.so);
	if (data->tex.we)
		free(data->tex.we);
	if (data->tex.ea)
		free(data->tex.ea);
	if (data->map_line)
		free(data->map_line);
	if (data->grid)
	{
		i = 0;
		while (data->grid[i])
		{
			free(data->grid[i]);
			i++;
		}
		free(data->grid);
	}
}
