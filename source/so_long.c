/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:03:05 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/15 13:23:47 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/minilibx-linux/mlx.h"
#include "so_long.h"
#include <stdlib.h>

static int	check_extension(char *file_name)
{
	char	*file_extension;
	size_t	i;

	i = ft_strlen(file_name);
	if (file_name[i - 5] == '/')
	{
		ft_putendl_fd("Error\nInvalid map name", 2);
		exit (1);
	}
	file_extension = ft_strchr(file_name, '.');
	if (file_extension)
	{
		if (!ft_strncmp(file_extension, ".ber", 4))
			return (0);
	}
	ft_putendl_fd("Error\nInvalid map extension", 2);
	exit (1);
}

static void	mlx_check(t_game *game)
{
	mlx_hook(game->windows, 2, 1L << 0, player_check, game);
	mlx_hook(game->windows, 17, 0, close_button, game);
	mlx_loop(game->ginit);
}

int	main(int ac, char **av)
{
	t_game	*game;
	char	*error_msg;

	if (ac != 2)
	{
		ft_putendl_fd("Error\nOver two arguman", 2);
		return (1);
	}
	check_extension(av[1]);
	game = (t_game *)ft_calloc(1, sizeof(t_game));
	error_control(game, "Error\nAllocation fail", game);
	start_game(game);
	import_game_images(game);
	game->map.map = read_map(av[1], game);
	error_control(game, "Error\nAllocation map", game->map.map);
	check_map_size(game);
	error_msg = is_map_valid(av[1], game);
	if (error_msg)
		error_control(game, error_msg, NULL);
	open_display(game);
	load_map(game);
	spawn_character(game);
	mlx_check(game);
}
