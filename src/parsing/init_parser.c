/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_parser.c                                      :+:      :+:    :+:   */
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
** Aceita apenas "<algo>.cub". Recusa ".cub" sozinho e "dir/.cub".
*/
int	valid_extension(char *path)
{
	size_t	len;

	if (!path)
		return (print_error("Usage: ./cub3D <map.cub>"), 0);
	len = ft_strlen(path);
	if (len < 5 || ft_strncmp(path + len - 4, ".cub", 4) != 0
		|| path[len - 5] == '/')
	{
		print_error("Invalid file extension (expected .cub)");
		return (0);
	}
	return (1);
}

/*
** Le o resto do arquivo ate o EOF. Assim o buffer estatico do
** get_next_line e liberado mesmo quando paramos no meio por erro.
*/
void	drain_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}

/* abre o .cub recusando diretorios (open em diretorio nao falha) */
static int	open_cub(char *path)
{
	int	fd;

	fd = open(path, O_RDONLY | O_DIRECTORY);
	if (fd >= 0)
	{
		close(fd);
		print_error("Map path is a directory");
		return (-1);
	}
	fd = open(path, O_RDONLY);
	if (fd < 0)
		print_error("Cannot open .cub file");
	return (fd);
}

/*
** A primeira linha do mapa ja foi lida por parse_elements e esta em
** data->map_line; read_map assume a posse dela.
*/
static int	parse_map_content(int fd, t_data *data)
{
	char	*first;

	first = data->map_line;
	data->map_line = NULL;
	data->grid = read_map(fd, first);
	if (!data->grid)
		return (-1);
	return (validate_map(data));
}

int	parse_cub_file(char *path, t_data *data)
{
	int	fd;

	ft_bzero(data, sizeof(t_data));
	fd = open_cub(path);
	if (fd < 0)
		return (-1);
	if (parse_elements(fd, data) < 0 || parse_map_content(fd, data) < 0)
	{
		drain_fd(fd);
		close(fd);
		free_data(data);
		return (-1);
	}
	close(fd);
	return (0);
}
