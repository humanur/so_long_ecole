/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:02:40 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/14 20:03:46 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/minilibx-linux/mlx.h"
#include "so_long.h"

void	start_game(t_game *game)
{
	game->ginit = mlx_init();
	error_control(game, "Error\nmlx_init failed", game->ginit);
}

void	open_display(t_game *game)
{
	int	i;
	int	j;

	i = game->map.map_width * TILE_SIZE;
	j = game->map.map_height * TILE_SIZE;
	is_format_valid(game);
	game->windows = mlx_new_window(game->ginit, i, j, "so long");
	error_control(game, "Error\nCan't open window", game->windows);
}

void	spawn_point(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map.map[y])
	{
		x = 0;
		while (game->map.map[y][x])
		{
			if (game->map.map[y][x] == 'P')
			{
				game->position_x = x * TILE_SIZE;
				game->position_y = y * TILE_SIZE;
				return ;
			}
			x++;
		}
		y++;
	}
}

void	spawn_character(t_game *game)
{
	mlx_put_image_to_window(game->ginit, game->windows,
		game->player,
		game->position_x,
		game->position_y);
}

int	*import_game_images(t_game *game)
{
	int	x;
	int	y;

	game->player = mlx_xpm_file_to_image(game->ginit,
			"pixel/character/player_48.xpm",
			&game->player_width, &game->player_height);
	game->wall = mlx_xpm_file_to_image(game->ginit,
			"pixel/map/wall_48_1.xpm", &x, &y);
	game->floor = mlx_xpm_file_to_image(game->ginit,
			"pixel/background/floor_48.xpm", &x, &y);
	game->key = mlx_xpm_file_to_image(game->ginit,
			"pixel/coin/collect_48.xpm", &x, &y);
	game->exit = mlx_xpm_file_to_image(game->ginit,
			"pixel/exit_point/exit_48.xpm", &x, &y);
	if (!game->player
		|| !game->wall
		|| !game->floor
		|| !game->key)
		error_control(game, "Error\nImg open failed", NULL);
	return (0);
}
