NAME = so_long

SRCS = so_long.c utils.c map.c errors.c characters.c images.c move.c

MLX_DIR = lib/libmlx
MLX = $(MLX_DIR)/libmlx.a
LIBFT_DIR = lib/libft
LIBFT = $(LIBFT_DIR)/libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(LIBFT_DIR) -I$(MLX_DIR)
RM = rm -rf

$(NAME): $(LIBFT) $(MLX) $(SRCS)
	@$(CC) $(CFLAGS) $(SRCS) -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz -o $(NAME)

all: $(NAME)

$(LIBFT): $(LIBFT_DIR)/get_next_line/get_next_line.c $(LIBFT_DIR)/get_next_line/get_next_line_utils.c
	@make -s -C $(LIBFT_DIR) >/dev/null 2>&1

$(MLX):
	@curl -s -O https://cdn.intra.42.fr/document/document/32168/minilibx-linux.tgz >/dev/null 2>&1
	@tar -xvf minilibx-linux.tgz >/dev/null 2>&1
	@mkdir -p $(MLX_DIR)
	@mv minilibx-linux/* $(MLX_DIR)
	@$(RM) minilibx-linux
	@$(RM) minilibx-linux.tgz
	@make -s -C $(MLX_DIR) >/dev/null 2>&1

clean:
	@make -s -C $(LIBFT_DIR) clean >/dev/null 2>&1
	@make -s -C $(MLX_DIR) clean >/dev/null 2>&1
	@$(RM) $(MLX_DIR)

fclean: clean
	@make -s -C $(LIBFT_DIR) fclean >/dev/null 2>&1
	@$(RM) $(NAME)
	@$(RM) $(MLX_DIR)

re: fclean $(NAME)

.PHONY: all clean fclean re
