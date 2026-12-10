/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:02:57 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/14 20:02:59 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/minilibx-linux/mlx.h"
#include "so_long.h"

static void	render_image(t_game *game, void *img, int x, int y)
{
	mlx_put_image_to_window(game->ginit, game->windows, img, x, y);
}

void	is_format_valid(t_game *game)
{
	int	x;
	int	y;
	int	tmp;

	y = 0;
	tmp = 0;
	while (game->map.map[y])
	{
		x = 0;
		while (game->map.map[y][x])
		{
			tmp = game->map.map[y][x];
			if (tmp != 'P' && tmp != 'E' && tmp != 'C'
				&& tmp != '0' && tmp != '1')
				error_control(game, "Error\nMap invalid parameter", NULL);
			x++;
		}
		y++;
	}
}

void	load_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map.map[y])
	{
		x = 0;
		while (game->map.map[y][x])
		{
			if (game->map.map[y][x] == '1')
				render_image(game, game->wall, x * TILE_SIZE, y * TILE_SIZE);
			else if (game->map.map[y][x] == 'C')
			{
				render_image(game, game->key, x * TILE_SIZE, y * TILE_SIZE);
				game->key_count++;
			}
			else if (game->map.map[y][x] == 'E')
				render_image(game, game->exit, x * TILE_SIZE, y * TILE_SIZE);
			else
				render_image(game, game->floor, x * TILE_SIZE, y * TILE_SIZE);
			x++;
		}
		y++;
	}
}
