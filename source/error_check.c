/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:01:36 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/15 13:28:37 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/minilibx-linux/mlx.h"
#include "so_long.h"
#include <stdlib.h>

static void	destroy_image(t_game *game)
{
	if (!game)
		return ;
	if (game->player)
		mlx_destroy_image(game->ginit, game->player);
	if (game->floor)
		mlx_destroy_image(game->ginit, game->floor);
	if (game->wall)
		mlx_destroy_image(game->ginit, game->wall);
	if (game->key)
		mlx_destroy_image(game->ginit, game->key);
	if (game->exit)
		mlx_destroy_image(game->ginit, game->exit);
}

static void	game_over(t_game *game, int status)
{
	destroy_image(game);
	if (game)
	{
		free_map(game->map.map_clone);
		free_map(game->map.map);
	}
	if (game && game->windows)
		mlx_destroy_window(game->ginit, game->windows);
	if (game && game->ginit)
		mlx_destroy_display(game->ginit);
	if (game && game->ginit)
		free(game->ginit);
	if (game)
		free(game);
	exit(status);
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		if (map[i])
			free(map[i]);
		i++;
	}
	if (map)
		free(map);
}

void	error_control(t_game *game, char *error_message, void *a)
{
	if (a)
		return ;
	ft_putendl_fd(error_message, 2);
	game_over(game, 1);
}

int	close_button(t_game *game)
{
	ft_putendl_fd("Game closed", 1);
	game_over(game, 0);
	return (0);
}
