/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:57:53 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:57:54 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "stdlib.h"
#include "lib/libmlx/mlx.h"
#include "lib/libft/libft.h"
#include "so_long.h"

static void	initialize_game(t_game *game)
{
	game->mlx = NULL;
	game->win = NULL;
	game->map = NULL;
	game->images.gr0 = NULL;
	game->images.col = NULL;
	game->images.exit = NULL;
	game->images.ply = NULL;
	game->images.wall = NULL;
	game->collectibles = 0;
	game->player.moves = 0;
}

static void	open_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		error_and_exit(32, "MLX init failed: couldn't create window.", game);
	game->win = mlx_new_window(game->mlx, game->map->width * 64,
			game->map->height * 64, "so_long");
	if (!game->win)
		error_and_exit(33, "Failed to open window.", game);
	ft_init_images(game);
	ft_put_images(game);
	mlx_key_hook(game->win, ft_key_hook, game);
	mlx_hook(game->win, BUTTON_EXIT, 0, exit_game, game);
	mlx_loop(game->mlx);
}

int	main(int argc, char **argv)
{
	t_game	*game;

	if (argc != 2)
		error_and_exit(1, "Wrong number of arguments.", NULL);
	game = (t_game *)malloc(sizeof(t_game));
	if (!game)
		error_and_exit(2, "Memory allocation failed for game struct.", game);
	initialize_game(game);
	check_map(game, argv[1]);
	if (game->map->height > 20 || game->map->width > 40)
		error_and_exit(31, "map is too big in order to play", game);
	open_window(game);
}
