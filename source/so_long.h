/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:03:13 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/15 12:55:04 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../lib/libft/libft.h"

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_ESC 65307
# define TILE_SIZE 48

typedef struct s_counts
{
	int	e_count;
	int	p_count;
	int	c_count;
}	t_counts;

typedef struct s_map
{
	char	**map;
	char	**map_clone;
	int		map_width;
	int		map_height;
}	t_map;

typedef struct s_game
{
	void		*ginit;
	void		*windows;
	t_map		map;
	int			position_x;
	int			position_y;
	int			player_width;
	int			player_height;
	int			step_count;
	int			key_count;
	int			buttons;
	void		*player;
	void		*wall;
	void		*floor;
	void		*key;
	void		*exit;
}	t_game;

void	start_game(t_game *game);
void	open_display(t_game *game);
void	spawn_character(t_game *game);
int		*import_game_images(t_game *game);
int		player_check(int keycode, t_game *game);
void	load_map(t_game *game);
char	**read_map(char *map_path, t_game *game);
void	check_map_size(t_game *game);
char	*is_map_valid(char *map_path, t_game *game);
void	error_control(t_game *game, char *error_mesage, void *a);
void	free_map(char **map);
int		close_button(t_game *game);
void	spawn_point(t_game *game);
void	is_format_valid(t_game *game);

#endif
