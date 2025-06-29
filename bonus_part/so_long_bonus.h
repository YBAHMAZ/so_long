/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 15:28:19 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/29 14:22:55 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef  SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include "/home/ybahmaz/include/minilibx-linux/mlx.h"
# include "../get_next_line.h"
# include <stdlib.h>
# include <fcntl.h>

# define ASPEED 11000
# define ESPEED 4000
# define SIZE 32
# define UP 119
# define DOWN 115
# define LEFT 97
# define RIGHT 100
# define ESC 65307

typedef struct s_map
{
	int		n_move;
	int		width;
	int		height;
	char	**map_data;
	void	*wall_img;
	void	*player_img;
	void	*collect_img;
	void	*enemy_img;
	void	*exit_img;
	void	*bg;
	int		x;
	int		y;
	int		c;
}	t_map;

typedef struct s_enemy
{
	int		x;
	int		y;
	int		direction;
	int		vdirection;
}	t_enemy;

typedef struct s_mlx_data
{
	t_enemy	*enemies;
	int		count_enemy;
	void	*frames[3];
	int		current;
	void	*mlx_ptr;
	void	*window;
	t_map	*map;
}	t_mlx_data;

int		ft_get_map_size(int *width, int *height, char *name_map);
int		ft_read_map(t_map *map, char *name_map);
void	ft_check_map(t_map *map, t_mlx_data *data);
void	ft_close_window(t_mlx_data *data, int n);
int		ft_check_error(t_map *map);
int		ft_check_path(t_map *map);
int		ft_check_components(t_map *map, char c);
void	ft_find_player(t_map *map);
void	ft_free(char **arr);
int		ft_handle_input(int key, t_mlx_data *data);
int		ft_strcmp(char *s1, char *s2);
int		ft_animation(t_mlx_data *data);
void	ft_init_enemy(t_mlx_data *data, t_map *map);
char	*ft_itoa(int n);

#endif