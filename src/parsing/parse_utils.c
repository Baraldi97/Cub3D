/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bdavid-b <bdavid-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by bdavid-b          #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by bdavid-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "error_utils.h"

/* linha vazia ou so com espacos/tabs/quebra de linha */
int	is_blank_line(char *line)
{
	int	i;

	if (!line)
		return (1);
	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n'
			&& line[i] != '\r')
			return (0);
		i++;
	}
	return (1);
}

/*
** Se a linha comeca com o identificador seguido de espaco/tab,
** retorna um ponteiro para o valor (sem espacos na frente).
** Caso contrario, retorna NULL. "NOx" ou "FF" nao casam.
*/
char	*trim_identifier(char *line, char *id)
{
	size_t	len;

	len = ft_strlen(id);
	if (ft_strncmp(line, id, len) != 0)
		return (NULL);
	if (line[len] != ' ' && line[len] != '\t')
		return (NULL);
	line += len;
	while (*line == ' ' || *line == '\t')
		line++;
	return (line);
}

/* a primeira linha do mapa tem '0' ou '1' como 1o caractere visivel */
int	is_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ')
		i++;
	return (line[i] == '1' || line[i] == '0');
}

int	check_all_elements(t_data *data)
{
	if (data->flags != FLAG_ALL)
	{
		print_error("Missing one or more required elements "
			"(NO/SO/WE/EA/F/C)");
		return (-1);
	}
	return (0);
}

/* remove '\n', '\r' e espacos/tabs do fim da string */
void	strip_newline(char *str)
{
	int	len;

	if (!str)
		return ;
	len = ft_strlen(str);
	while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r'
			|| str[len - 1] == ' ' || str[len - 1] == '\t'))
	{
		str[len - 1] = '\0';
		len--;
	}
}
