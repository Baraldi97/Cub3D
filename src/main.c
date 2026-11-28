/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcosta <rcosta@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:55:00 by rcosta            #+#    #+#             */
/*   Updated: 2026/11/28 19:55:00 by rcosta           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	zero_game(t_game *g)
{
	unsigned char	*bytes;
	size_t			i;

	bytes = (unsigned char *)g;
	i = 0;
	while (i < sizeof(t_game))
	{
		bytes[i] = 0;
		i++;
	}
}

static void	set_hooks(t_game *g)
{
	mlx_hook(g->win, 2, 1L << 0, key_press, g);
	mlx_hook(g->win, 3, 1L << 1, key_release, g);
	mlx_hook(g->win, 10, 1L << 21, focus_out, g);
	mlx_hook(g->win, 17, 1L << 17, close_game, g);
	mlx_loop_hook(g->mlx, game_loop, g);
}

int	main(int argc, char **argv)
{
	t_game	game;

	zero_game(&game);
	if (argc != 2)
		return (print_error("uso: ./cub3D <mapa.cub>"), 1);
	if (parse_scene(argv[1], &game.map) != 0)
	{
		free_map(&game.map);
		return (1);
	}
	init_player(&game);
	init_window(&game);
	load_textures(&game);
	game.last_time = get_time();
	set_hooks(&game);
	mlx_loop(game.mlx);
	cleanup(&game);
	return (0);
}
