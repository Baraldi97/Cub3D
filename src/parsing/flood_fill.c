/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "error_utils.h"

/* fora da grade (inclusive linhas mais curtas) conta como vazio ' ' */
static char	get_char(t_fill *f, int y, int x)
{
	if (y < 0 || y >= f->height || x < 0)
		return (' ');
	if (x >= (int)ft_strlen(f->grid[y]))
		return (' ');
	return (f->grid[y][x]);
}

static int	is_walkable(char c)
{
	return (c != '\0' && ft_strchr(WALKABLE, c) != NULL);
}

/*
** Retorna 1 se, a partir de (y, x), da pra chegar num espaco ou na
** borda da grade sem atravessar parede: o mapa "vaza".
*/
static int	flood_fill(t_fill *f, int y, int x)
{
	char	c;

	c = get_char(f, y, x);
	if (c == ' ')
		return (1);
	if (c == '1' || f->visited[y][x])
		return (0);
	f->visited[y][x] = 1;
	if (flood_fill(f, y - 1, x) || flood_fill(f, y + 1, x)
		|| flood_fill(f, y, x - 1) || flood_fill(f, y, x + 1))
		return (1);
	return (0);
}

/*
** Inicia o flood fill em TODA celula andavel ainda nao visitada,
** nao so no jogador: assim "ilhas" de 0 abertas tambem sao pegas.
*/
static int	scan_cells(t_fill *f)
{
	int	y;
	int	x;

	y = 0;
	while (y < f->height)
	{
		x = 0;
		while (f->grid[y][x])
		{
			if (is_walkable(f->grid[y][x]) && !f->visited[y][x]
				&& flood_fill(f, y, x))
				return (1);
			x++;
		}
		y++;
	}
	return (0);
}

int	check_closed_map(t_data *data)
{
	t_fill	f;
	int		leak;

	f.grid = data->grid;
	f.height = map_height(data->grid);
	f.visited = alloc_grid(f.height, map_width(data->grid, f.height));
	if (!f.visited)
	{
		print_error("Memory allocation failed");
		return (-1);
	}
	leak = scan_cells(&f);
	free_grid(f.visited);
	if (leak)
	{
		print_error("Map is not closed (leak detected)");
		return (-1);
	}
	return (0);
}
