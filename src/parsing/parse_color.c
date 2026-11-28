/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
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
** Le um numero de 0 a 255, aceitando espacos em volta.
** Avanca *s ate depois do numero.
*/
static int	parse_component(char **s, int *out)
{
	int	value;
	int	digits;

	while (**s == ' ' || **s == '\t')
		(*s)++;
	value = 0;
	digits = 0;
	while (**s >= '0' && **s <= '9')
	{
		value = value * 10 + (**s - '0');
		if (value > 255)
			return (-1);
		digits++;
		(*s)++;
	}
	while (**s == ' ' || **s == '\t')
		(*s)++;
	if (digits == 0)
		return (-1);
	*out = value;
	return (0);
}

/* exige exatamente "R,G,B" e nada depois */
static int	get_rgb(char *raw, int rgb[3])
{
	int	i;

	i = 0;
	while (i < 3)
	{
		if (parse_component(&raw, &rgb[i]) < 0)
			return (-1);
		if (i < 2 && *raw != ',')
			return (-1);
		if (i < 2)
			raw++;
		i++;
	}
	if (*raw != '\0')
		return (-1);
	return (0);
}

int	parse_color(char *raw, int *color)
{
	int	rgb[3];

	if (!raw || get_rgb(raw, rgb) < 0)
	{
		print_error("Invalid RGB format (expected R,G,B in [0,255])");
		return (-1);
	}
	*color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	return (0);
}
