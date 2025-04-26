/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:57:58 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:58:02 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stdlib.h"
#include "so_long.h"
#include "lib/libmlx/mlx.h"
#include "lib/libft/libft.h"

int	exit_game(t_game *game)
{
	mlx_destroy_image(game->mlx, game->images.ply);
	mlx_destroy_image(game->mlx, game->images.exit);
	mlx_destroy_image(game->mlx, game->images.col);
	mlx_destroy_image(game->mlx, game->images.gr0);
	mlx_destroy_image(game->mlx, game->images.wall);
	mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free_game(game);
	ft_printf("Exited.\n");
	exit(EXIT_SUCCESS);
}

static int	check_next_tile(t_game *game, int direction, char tile)
{
	if (direction == DIR_RIGHT)
	{
		if (game->map->board[game->player.y][game->player.x + 1] == tile)
			return (1);
	}
	else if (direction == DIR_LEFT)
	{
		if (game->map->board[game->player.y][game->player.x - 1] == tile)
			return (1);
	}
	else if (direction == DIR_DOWN)
	{
		if (game->map->board[game->player.y + 1][game->player.x] == tile)
			return (1);
	}
	else if (direction == DIR_UP)
	{
		if (game->map->board[game->player.y - 1][game->player.x] == tile)
			return (1);
	}
	return (0);
}

static int	check_move(t_game *game, int direction)
{
	if (check_next_tile(game, direction, '1'))
		return (0);
	if (check_next_tile(game, direction, 'C'))
		game->collectibles--;
	if (check_next_tile(game, direction, 'E')
		&& game->collectibles == 0)
	{
		game->player.moves++;
		ft_printf("YOU WON!\nTotal Move Count: %d\n", game->player.moves);
		exit_game(game);
	}
	game->player.moves++;
	ft_printf("Move count: %d\n", game->player.moves);
	return (1);
}

static void	move(t_game *game, int direction)
{
	if (!check_move(game, direction))
		return ;
	if (game->player.x == game->exit.x
		&& game->player.y == game->exit.y)
		game->map->board[game->player.y][game->player.x] = 'E';
	else
		game->map->board[game->player.y][game->player.x] = '0';
	if (direction == DIR_RIGHT)
		game->player.x++;
	else if (direction == DIR_LEFT)
		game->player.x--;
	else if (direction == DIR_DOWN)
		game->player.y++;
	else if (direction == DIR_UP)
		game->player.y--;
	game->map->board[game->player.y][game->player.x] = 'P';
}

int	ft_key_hook(int key, t_game *game)
{
	if (key == KEY_ESC)
		exit_game(game);
	else if (key == KEY_A || key == KEY_LEFT)
		move(game, DIR_LEFT);
	else if (key == KEY_D || key == KEY_RIGHT)
		move(game, DIR_RIGHT);
	else if (key == KEY_W || key == KEY_UP)
		move(game, DIR_UP);
	else if (key == KEY_S || key == KEY_DOWN)
		move(game, DIR_DOWN);
	ft_put_images(game);
	return (0);
}
