/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsagman <amsagman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:02:46 by amsagman          #+#    #+#             */
/*   Updated: 2025/04/15 13:22:54 by amsagman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/libft/get_next_line/get_next_line.h"
#include "so_long.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

static int	open_file(char *map_path)
{
	int	fd;

	fd = open(map_path, O_RDONLY);
	if (!fd)
	{
		ft_printf("Error\nFile couldn't opened");
		return (0);
	}
	return (fd);
}

static int	check_height(char **map, int f_len)
{
	int	i;

	i = 0;
	while (map && map[i])
		i++;
	if (f_len != i)
	{
		free_map(map);
		return (1);
	}
	return (0);
}

static char	*get_map_height(int fd, int *height_len)
{
	char	*line;
	char	*temp;
	char	*joined_map;

	joined_map = NULL;
	line = get_next_line(fd);
	while (line)
	{
		*height_len += 1;
		temp = joined_map;
		joined_map = ft_strjoin(joined_map, line);
		if (temp)
			free(temp);
		free(line);
		line = get_next_line(fd);
	}
	return (joined_map);
}

char	**read_map(char *map_path, t_game *game)
{
	int		fd;
	char	**map;
	char	*joined_map;
	int		len;

	len = 0;
	fd = open_file(map_path);
	if (fd <= 0)
		return (NULL);
	joined_map = get_map_height(fd, &len);
	close(fd);
	if (!joined_map)
		return (NULL);
	map = ft_split(joined_map, '\n');
	if (check_height(map, len))
	{
		free(joined_map);
		error_control(game, "Error\nGap allert", NULL);
	}
	return (free(joined_map), map);
}
