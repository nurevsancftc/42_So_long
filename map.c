/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:58:07 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:58:10 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fcntl.h"
#include "stdlib.h"
#include "lib/libft/libft.h"
#include "so_long.h"

void	border_check(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map->height)
	{
		x = 0;
		if (y == 0 || y == game->map->height - 1)
		{
			while (x < game->map->width)
				if (game->map->board[y][x++] != '1')
					error_and_exit(14, "Map must be enclosed by walls.", game);
		}
		else
		{
			if (game->map->board[y][x] != '1'
				|| game->map->board[y][game->map->width - 1] != '1')
				error_and_exit(16, "Map must be enclosed by walls.", game);
		}
		y++;
	}
}

static void	check_map_shape(t_game *game)
{
	int		height;
	int		width;
	char	*line;
	int		fd;

	fd = open(game->map->path, O_RDONLY);
	if (fd == -1)
		error_and_exit(6, "Map file could not be opened.", game);
	height = 0;
	width = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (width != 0)
			compare_width(game, width, line);
		width = row_len(line);
		height++;
		free(line);
	}
	game->map->height = height;
	game->map->width = width; 
	if (close(fd) == -1)
		error_and_exit(7, "Map file could not be closed.", game);

}

void	read_map(t_game *game, char *map_path)
{
	char	*line;
	int		fd;
	int		i;

	game->map->path = map_path;
	check_map_shape(game);
	fd = open(game->map->path, O_RDONLY);
	if (fd == -1)
		error_and_exit(8, "Map file could not be opened.", game);
	game->map->board = (char **)malloc(game->map->height * sizeof(char *));
	if (!game->map->board)
		error_and_exit(9, "game.map.board could not be allocated.", game);
	i = 0;
	while (i < game->map->height)
	{
		line = get_next_line(fd);
		if (!line)
			error_and_exit(10, "Map line could not be read.", game);
		game->map->board[i] = line;
		if (!game->map->board[i])
			error_and_exit(11, "game.map.board item could be allocated", game);
		i++;
	}
	if (close(fd) == -1)
		error_and_exit(15, "Map file could not be closed.", game);
}

void	check_map(t_game *game, char *map_path)
{
	char	*file_ext;

	if (!map_path)
		error_and_exit(3, "Map path can not be NULL", game);
	file_ext = ft_strnstr(map_path, ".ber", ft_strlen(map_path));
	if (!file_ext || ft_strncmp(file_ext, ".ber", ft_strlen(file_ext)) != 0)
		error_and_exit(4, "Check the file path and extension (.ber).", game);
	game->map = (t_map *) ft_calloc(1, sizeof(t_map));
	if (!game->map)
		error_and_exit(5, "game.map could not be allocated", game);
	read_map(game, map_path);
	border_check(game);
	check_map_characters(game);
}
