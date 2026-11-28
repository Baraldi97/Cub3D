/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "error_utils.h"

/*
** Acrescenta line ao fim de grid (NULL-terminated). Assume a posse
** de line e de grid: em falha de malloc, libera ambos.
*/
static char	**add_line_to_grid(char **grid, char *line)
{
	char	**new_grid;
	int		n;
	int		i;

	n = 0;
	while (grid && grid[n])
		n++;
	new_grid = malloc(sizeof(char *) * (n + 2));
	if (!new_grid)
	{
		free(line);
		free_grid(grid);
		print_error("Memory allocation failed");
		return (NULL);
	}
	i = -1;
	while (++i < n)
		new_grid[i] = grid[i];
	new_grid[n] = line;
	new_grid[n + 1] = NULL;
	free(grid);
	return (new_grid);
}

/*
** Depois que o mapa termina (linha vazia), so podem vir linhas
** vazias. Qualquer outra coisa e erro: linha vazia no meio do mapa
** ou elemento depois do mapa. Le ate o EOF de qualquer forma.
*/
static int	check_after_map(int fd, char *line)
{
	int	error;

	error = 0;
	while (line)
	{
		if (!is_blank_line(line))
			error = 1;
		free(line);
		line = get_next_line(fd);
	}
	if (error)
	{
		print_error("Empty line inside map or content after map");
		return (-1);
	}
	return (0);
}

char	**read_map(int fd, char *first_line)
{
	char	**grid;
	char	*line;

	grid = NULL;
	line = first_line;
	while (line && !is_blank_line(line))
	{
		strip_newline(line);
		grid = add_line_to_grid(grid, line);
		if (!grid)
			return (NULL);
		line = get_next_line(fd);
	}
	if (check_after_map(fd, line) < 0)
	{
		free_grid(grid);
		return (NULL);
	}
	return (grid);
}

int	validate_map(t_data *data)
{
	if (!data->grid || !data->grid[0])
		return (print_error("Missing map after elements"), -1);
	if (validate_map_chars(data) < 0)
		return (-1);
	if (find_player(data) < 0)
		return (-1);
	if (check_closed_map(data) < 0)
		return (-1);
	return (0);
}
