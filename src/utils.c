/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= img->width || y >= img->height)
		return ;
	dst = img->data_addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = (unsigned int)color;
}

int	get_tex_color(t_img *tex, int x, int y)
{
	char	*src;

	src = tex->data_addr + (y * tex->line_len + x * (tex->bpp / 8));
	return (*(unsigned int *)src);
}

static int	row_len(char *row)
{
	int	len;

	len = 0;
	while (row[len])
		len++;
	return (len);
}

int	is_wall_cell(t_game *g, int x, int y)
{
	char	c;

	if (y < 0 || y >= g->map.height || x < 0)
		return (1);
	if (!g->map.grid[y] || x >= row_len(g->map.grid[y]))
		return (1);
	c = g->map.grid[y][x];
	return (c == '1' || c == ' ');
}

int	is_wall(t_game *g, double x, double y)
{
	if (x < 0 || y < 0)
		return (1);
	return (is_wall_cell(g, (int)x, (int)y));
}
