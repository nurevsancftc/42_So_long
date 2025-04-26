/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 13:57:48 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 13:57:49 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef  SO_LONG_H
# define SO_LONG_H

# define BUTTON_EXIT 17

# define KEY_A 0x0061
# define KEY_S 0x0073
# define KEY_D 0x0064
# define KEY_W 0x0077
# define KEY_ESC 0xff1b
# define KEY_LEFT 0xff51
# define KEY_RIGHT 0xff53
# define KEY_DOWN 0xff54
# define KEY_UP 0xff52

# define DIR_LEFT 	2004
# define DIR_RIGHT 	2002
# define DIR_UP 	1327
# define DIR_DOWN 	2304

typedef struct s_map
{
	char	*path;
	int		width;
	int		height;
	char	**board;
}			t_map;

typedef struct s_player
{
	int	x;
	int	y;
	int	moves;
}		t_player;

typedef struct s_images
{
	void	*ply;
	void	*col;
	void	*exit;
	void	*wall;
	void	*gr0;
}			t_images;

typedef struct s_exit
{
	int	x;
	int	y;
}		t_exit;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_map		*map;
	t_player	player;
	t_images	images;
	int			collectibles;
	t_exit		exit;
}				t_game;

void	error_and_exit(int err_no, char *error_message, t_game *game);
void	free_game(t_game *game);
void	check_map(t_game *game, char *map_path);
void	read_map(t_game *game, char *map_path);
void	border_check(t_game *game);
void	compare_width(t_game *game, int old_width, char *line);
int		row_len(char *str);
void	check_map_characters(t_game *game);
void	update_positions(t_game *game, int w, int h);
void	ft_fill_flood(int x, int y, t_map *map);
void	ft_init_images(t_game *game);
void	ft_put_images(t_game *game);
int		ft_key_hook(int key, t_game *game);
int		exit_game(t_game *game);

#endif