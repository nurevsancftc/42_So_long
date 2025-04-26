/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   images.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:58:16 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:58:19 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "lib/libmlx/mlx.h"

static void	put_images(t_game *game, char c, int x, int y)
{
	if (c != '1')
		mlx_put_image_to_window(game->mlx, game->win, game->images.gr0, x, y);
	if (c == '1')
		mlx_put_image_to_window(game->mlx, game->win, game->images.wall, x, y);
	if (c == 'P')
		mlx_put_image_to_window(game->mlx, game->win, game->images.ply, x, y);
	if (c == 'C')
		mlx_put_image_to_window(game->mlx, game->win, game->images.col, x, y);
	if (c == 'E')
		mlx_put_image_to_window(game->mlx, game->win, game->images.exit, x, y);
}

void	ft_put_images(t_game *game)
{
	int	h;
	int	w;

	h = 0;
	while (h < game->map->height)
	{
		w = 0;
		while (w < game->map->width)
		{
			put_images(game, game->map->board[h][w], w * 64, h * 64);
			w++;
		}
		h++;
	}
}

void	ft_init_images(t_game *game)
{
	int	x;
	int	y;

	game->images.ply = mlx_xpm_file_to_image(game->mlx,
			"textures/mario.xpm", &x, &y);
	if (!game->images.ply)
		error_and_exit(34, "'textures/mario.xpm' file cannot be found", game);
	game->images.exit = mlx_xpm_file_to_image(game->mlx,
			"textures/exit.xpm", &x, &y);
	if (!game->images.exit)
		error_and_exit(35, "'textures/exit.xpm' file cannot be found", game);
	game->images.col = mlx_xpm_file_to_image(game->mlx,
			"textures/gold.xpm", &x, &y);
	if (!game->images.col)
		error_and_exit(36, "'textures/gold.xpm' file cannot be found", game);
	game->images.gr0 = mlx_xpm_file_to_image(game->mlx,
			"textures/grass.xpm", &x, &y);
	if (!game->images.gr0)
		error_and_exit(37, "'textures/grass.xpm' file cannot be found", game);
	game->images.wall = mlx_xpm_file_to_image(game->mlx,
			"textures/wall.xpm", &x, &y);
	if (!game->images.wall)
		error_and_exit(38, "'textures/wall.xpm' file can not be found", game);
}
