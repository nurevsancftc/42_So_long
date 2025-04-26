/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   characters.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:58:32 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:58:35 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "lib/libft/libft.h"

static int	count_char_map(t_map *map, char c)
{
	int	count;
	int	h;
	int	w;

	h = 0;
	count = 0;
	while (h < map->height)
	{
		w = 0;
		while (w < map->width)
		{
			if (c == map->board[h][w])
				count++;
			w++;
		}
		h++;
	}
	return (count);
}

static void	reachability_check(t_game *game)
{
	t_map	tmp;
	int		i;

	tmp.height = game->map->height;
	tmp.width = game->map->width;
	i = 0;
	tmp.board = (char **) ft_calloc(tmp.height, sizeof(char *));
	if (!tmp.board)
		error_and_exit(21, "Memory allocation for tmp.board has failed.", game);
	while (i < tmp.height)
	{
		tmp.board[i] = ft_strdup(game->map->board[i]);
		i++;
	}
	ft_fill_flood(game->player.x, game->player.y, &tmp);
	if ((count_char_map(&tmp, 'P') != 0)
		|| (count_char_map(&tmp, 'E') != 0)
		|| (count_char_map(&tmp, 'C') != 0))
		error_and_exit(21, "Unreachable character(s) detected.", game);
	i = 0;
	while (i < tmp.height)
		free(tmp.board[i++]);
	free(tmp.board);
}

static int	char_count(t_game *game, char c)
{
	int	count;
	int	h;
	int	w;

	h = 0;
	count = 0;
	while (h < game->map->height)
	{
		w = 0;
		while (w < game->map->width)
		{
			if (c == game->map->board[h][w])
				count++;
			update_positions(game, w, h);
			w++;
		}
		h++;
	}
	return (count);
}

static void	check_characters(t_game *game)
{
	int	h;
	int	w;

	h = 0;
	while (h < game->map->height)
	{
		w = 0;
		while (w < game->map->width)
		{
			if (!ft_strchr("10CPE", game->map->board[h][w]))
				error_and_exit(17, "Map contains invalid character(s).", game);
			w++;
		}
		h++;
	}
}

void	check_map_characters(t_game *game)
{
	check_characters(game);
	if (char_count(game, 'P') != 1)
		error_and_exit(18, "There should be 1 Player.", game);
	if (char_count(game, 'E') != 1)
		error_and_exit(19, "There should be 1 Exit.", game);
	game->collectibles = char_count(game, 'C');
	if (game->collectibles < 1)
		error_and_exit(20, "There should be at least 1 collectible.", game);
	reachability_check(game);
}
