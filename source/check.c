/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:02:23 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/15 13:16:40 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	wall_hw(t_game *game, int x, int y)
{
	int	wall;

	wall = (y == 0 || x == 0
			|| y == game->map.map_height - 1
			|| x == game->map.map_width - 1);
	if (wall && game->map.map[y][x] != '1')
		error_control(game, "Error\nMap perimeter invalid format", NULL);
	return ;
}

static void	flood_fill(char **map, int x, int y, t_counts *counts)
{
	if (x < 0 || y < 0 || !map[y] || !map[y][x])
		return ;
	if (map[y][x] == '1' || map[y][x] == 'H')
		return ;
	if (map[y][x] == 'P')
		counts->p_count++;
	else if (map[y][x] == 'E')
		counts->e_count++;
	else if (map[y][x] == 'C')
		counts->c_count++;
	map[y][x] = 'H';
	flood_fill(map, x - 1, y, counts);
	flood_fill(map, x + 1, y, counts);
	flood_fill(map, x, y - 1, counts);
	flood_fill(map, x, y + 1, counts);
}

static int	check_pce(char **map_pce, t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (map_pce[y])
	{
		x = 0;
		while (map_pce[y][x])
		{
			if (map_pce[y][x] == 'P'
					|| map_pce[y][x] == 'C'
					|| map_pce[y][x] == 'E')
				return (0);
			wall_hw(game, x, y);
			x++;
		}
		y++;
	}
	return (1);
}

void	check_map_size(t_game *game)
{
	int	w;
	int	h;
	int	tmp;

	h = 0;
	tmp = 0;
	error_control(game, "Error\nAllocation map", game->map.map[h]);
	while (game->map.map[h])
	{
		w = 0;
		while (game->map.map[h][w])
		{
			w++;
		}
		if (h == 0)
			tmp = w;
		if (tmp != w)
			error_control(game, "Error\nNot rectanguler", NULL);
		h++;
	}
	game->map.map_height = h;
	game->map.map_width = w;
}

char	*is_map_valid(char *map_path, t_game *game)
{
	t_counts	counts;

	counts.c_count = 0;
	counts.p_count = 0;
	counts.e_count = 0;
	spawn_point(game);
	game->map.map_clone = read_map(map_path, game);
	if (!game->map.map_clone)
		return ("Error\nAllocation fail");
	flood_fill(game->map.map_clone,
		game->position_x / 48,
		game->position_y / 48,
		&counts);
	if (counts.p_count != 1 || counts.e_count != 1 || counts.c_count <= 0)
		error_control(game, "Error\nWrong number of arguments", NULL);
	if (!check_pce(game->map.map_clone, game))
		error_control(game, "Error\nWrong number of arguments", NULL);
	return (NULL);
}
