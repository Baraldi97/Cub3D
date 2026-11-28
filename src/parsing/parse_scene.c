/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "parser.h"

/*
** Ponte entre o parser da Barbara e o motor: passa a posse de cada
** ponteiro de t_data para t_map. Nada e copiado nem liberado aqui;
** daqui em diante quem libera e o free_map do motor.
*/
static void	move_to_map(t_data *data, t_map *map)
{
	map->grid = data->grid;
	map->height = map_height(data->grid);
	map->width = map_width(data->grid, map->height);
	map->no_path = data->tex.no;
	map->so_path = data->tex.so;
	map->we_path = data->tex.we;
	map->ea_path = data->tex.ea;
	map->floor_color = data->floor_color;
	map->ceiling_color = data->ceiling_color;
}

/*
** Em erro, parse_cub_file ja imprimiu Error e liberou tudo o que
** alocou com free_data. map continua zerado, entao o free_map que o
** main chama depois nao libera nada duas vezes.
*/
int	parse_scene(char *path, t_map *map)
{
	t_data	data;

	if (!valid_extension(path))
		return (1);
	if (parse_cub_file(path, &data) != 0)
		return (1);
	move_to_map(&data, map);
	return (0);
}
