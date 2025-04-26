/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:57:43 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:57:44 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "so_long.h"

int	row_len(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	return (i);
}

void	compare_width(t_game *game, int old_width, char *line)
{
	if (!line)
		return ;
	if (line[0] == '\n')
		return ;
	if (old_width != row_len(line))
		error_and_exit(12, "Map rows must be equal in length.", game);
}

void	update_positions(t_game *game, int w, int h)
{
	if (game->map->board[h][w] == 'P')
	{
		game->player.x = w;
		game->player.y = h;
		game->player.moves = 0;
	}
	if (game->map->board[h][w] == 'E')
	{
		game->exit.x = w;
		game->exit.y = h;
	}
}

void	ft_fill_flood(int x, int y, t_map *map)
{
	if (x < 0 || x > map->width - 1 || y < 0 || y > map->height - 1)
		return ;
	if (map->board[y][x] != '1' && map->board[y][x] != 'X')
	{
		map->board[y][x] = 'X';
		ft_fill_flood(x, y - 1, map);
		ft_fill_flood(x, y + 1, map);
		ft_fill_flood(x - 1, y, map);
		ft_fill_flood(x + 1, y, map);
	}
}
