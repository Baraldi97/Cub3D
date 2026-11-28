/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "error_utils.h"

static int	has_xpm_extension(char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len < 5 || ft_strncmp(path + len - 4, ".xpm", 4) != 0)
		return (0);
	return (1);
}

/*
** Confere se o arquivo existe, se pode ser lido e se nao e um
** diretorio (open() em diretorio funciona, mas read() falha).
*/
int	open_texture(char *path)
{
	int		fd;
	char	c;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (-1);
	if (read(fd, &c, 1) < 0)
	{
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

int	set_texture(char **dst, char *value, int flag, t_data *data)
{
	if (data->flags & flag)
		return (print_error("Duplicate texture identifier"), -1);
	if (!*value || ft_strchr(value, ' ') || ft_strchr(value, '\t'))
		return (print_error("Invalid texture path"), -1);
	if (!has_xpm_extension(value))
		return (print_error("Texture must be a .xpm file"), -1);
	if (open_texture(value) < 0)
		return (print_error("Texture file not found or no permission"), -1);
	*dst = ft_strdup(value);
	if (!*dst)
		return (print_error("Memory allocation failed"), -1);
	data->flags |= flag;
	return (0);
}

int	set_color(int *dst, char *value, int flag, t_data *data)
{
	if (data->flags & flag)
		return (print_error("Duplicate color identifier"), -1);
	if (parse_color(value, dst) < 0)
		return (-1);
	data->flags |= flag;
	return (0);
}
