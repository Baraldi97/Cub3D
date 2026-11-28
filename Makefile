NAME		= cub3D

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -Iinclude -I$(LIBFT_DIR) -I$(MLX_DIR)

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
MLX_DIR		= minilibx-linux
MLX_LIB		= $(MLX_DIR)/libmlx.a
LIBS		= -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

HEADERS		= include/cub3d.h include/parser.h include/error_utils.h

# Parte grafica (Rodrigo)
GFX_SRCS	= src/main.c src/init_game.c src/init_player.c src/loop.c \
			  src/hooks.c src/movement.c src/render.c src/raycast.c \
			  src/draw_wall.c src/utils.c src/cleanup.c

# Parte do parsing (Barbara) e a ponte parse_scene
PARSE_SRCS	= src/parsing/parse_scene.c src/parsing/init_parser.c \
			  src/parsing/parse_elements.c src/parsing/parse_utils.c \
			  src/parsing/parse_texture.c src/parsing/parse_color.c \
			  src/parsing/read_map.c src/parsing/validate_chars.c \
			  src/parsing/find_player.c src/parsing/flood_fill.c \
			  src/parsing/map_utils.c src/parsing/error_utils.c

OBJ_DIR		= obj
OBJS		= $(GFX_SRCS:%.c=$(OBJ_DIR)/%.o) $(PARSE_SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean
	-$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
