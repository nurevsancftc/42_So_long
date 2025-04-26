/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:58:26 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:58:27 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stdlib.h"
#include "lib/libft/libft.h"
#include "so_long.h"

static void	free_map(t_map *map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	if (map->board)
		while (i < map->height)
			free(map->board[i++]);
	free(map->board);
	free(map);
}

void	free_game(t_game *game)
{
	if (!game)
		return ;
	free_map(game->map);
	free(game->mlx);
	free(game);
}

void	error_and_exit(int err_no, char *error_message, t_game *game)
{
	free_game(game);
	ft_putendl_fd("Error", 2);
	ft_putstr_fd("exited with (", 2);
	ft_putnbr_fd(err_no, 2);
	ft_putstr_fd("): ", 2);
	ft_putendl_fd(error_message, 2);
	exit(err_no);
}
