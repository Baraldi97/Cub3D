/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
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
** Interpreta uma linha de elemento (NO/SO/WE/EA/F/C).
** Espacos antes do identificador sao aceitos.
*/
int	parse_line(char *line, t_data *data)
{
	char	*value;

	while (*line == ' ' || *line == '\t')
		line++;
	value = trim_identifier(line, ID_NO);
	if (value)
		return (set_texture(&data->tex.no, value, FLAG_NO, data));
	value = trim_identifier(line, ID_SO);
	if (value)
		return (set_texture(&data->tex.so, value, FLAG_SO, data));
	value = trim_identifier(line, ID_WE);
	if (value)
		return (set_texture(&data->tex.we, value, FLAG_WE, data));
	value = trim_identifier(line, ID_EA);
	if (value)
		return (set_texture(&data->tex.ea, value, FLAG_EA, data));
	value = trim_identifier(line, ID_F);
	if (value)
		return (set_color(&data->floor_color, value, FLAG_F, data));
	value = trim_identifier(line, ID_C);
	if (value)
		return (set_color(&data->ceiling_color, value, FLAG_C, data));
	print_error("Invalid element identifier");
	return (-1);
}

/*
** Retorna 1 quando encontrou a primeira linha do mapa (guardada em
** data->map_line), 0 para continuar lendo e -1 em erro.
*/
static int	handle_line(char *line, t_data *data)
{
	int	ret;

	if (is_blank_line(line))
		return (free(line), 0);
	strip_newline(line);
	if (is_map_line(line))
	{
		if (check_all_elements(data) < 0)
			return (free(line), -1);
		data->map_line = line;
		return (1);
	}
	ret = parse_line(line, data);
	free(line);
	return (ret);
}

int	parse_elements(int fd, t_data *data)
{
	char	*line;
	int		ret;

	line = get_next_line(fd);
	while (line)
	{
		ret = handle_line(line, data);
		if (ret != 0)
		{
			if (ret > 0)
				return (0);
			return (-1);
		}
		line = get_next_line(fd);
	}
	if (check_all_elements(data) < 0)
		return (-1);
	print_error("Missing map after elements");
	return (-1);
}
