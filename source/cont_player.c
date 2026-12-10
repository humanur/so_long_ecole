/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cont_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 14:37:25 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/14 20:31:51 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "../lib/minilibx-linux/mlx.h"

static void	key_press_control(int *next_x, int *next_y, int keycode)
{
	if (keycode == KEY_W)
		*next_y -= TILE_SIZE;
	else if (keycode == KEY_S)
		*next_y += TILE_SIZE;
	else if (keycode == KEY_A)
		*next_x -= TILE_SIZE;
	else if (keycode == KEY_D)
		*next_x += TILE_SIZE;
}

static void	move_player(t_game *game, int next_x, int next_y, int keycode)
{
	int	map_x;
	int	map_y;

	key_press_control(&next_x, &next_y, keycode);
	map_x = next_x / TILE_SIZE;
	map_y = next_y / TILE_SIZE;
	if (game->map.map[map_y][map_x] == '1')
		return ;
	else if (keycode == KEY_A
		|| keycode == KEY_W
		|| keycode == KEY_D
		|| keycode == KEY_S)
	{
		game->step_count += 1;
		ft_printf("step_count: %d\n", game->step_count);
		if (game->map.map[map_y][map_x] == 'C')
		{
			game->buttons++;
			game->map.map[map_y][map_x] = '0';
		}
	}
	game->position_x = next_x;
	game->position_y = next_y;
	if (game->buttons == game->key_count && game->map.map[map_y][map_x] == 'E')
		close_button(game);
}

int	player_check(int keycode, t_game *game)
{
	int	last_x;
	int	last_y;

	last_x = game->position_x;
	last_y = game->position_y;
	if (keycode == KEY_ESC)
		close_button(game);
	else
		move_player(game, game->position_x, game->position_y, keycode);
	if (game->map.map[last_y / TILE_SIZE][last_x / TILE_SIZE] != 'E')
		mlx_put_image_to_window(game->ginit, game->windows,
			game->floor, last_x, last_y);
	if (game->map.map[last_y / TILE_SIZE][last_x / TILE_SIZE] == 'E')
		mlx_put_image_to_window(game->ginit, game->windows,
			game->exit, last_x, last_y);
	mlx_put_image_to_window(game->ginit, game->windows,
		game->player, game->position_x, game->position_y);
	return (0);
}
