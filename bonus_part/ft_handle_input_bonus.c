/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handle_input_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 13:26:49 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/02/17 10:05:35 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	ft_find_player(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	map->y = 0;
	map->x = 0;
	while (i < map->height)
	{
		j = 0;
		while (j < map->width)
		{
			if (map->map_data[i][j] == 'P')
			{
				map->y = i;
				map->x = j;
			}
			j++;
		}
		i++;
	}
}

void	ft_m_player(t_mlx_data *data, int new_x, int new_y, t_map *map)
{
	char	*str_move;

	map->map_data[new_y][new_x] = 'P';
	map->map_data[map->y][map->x] = '0';
	mlx_put_image_to_window(data->mlx_ptr,
		data->window, map->bg,
		map->x * SIZE, map->y * SIZE);
	mlx_put_image_to_window(data->mlx_ptr,
		data->window, map->player_img,
		new_x * SIZE, new_y * SIZE);
	map->y = new_y;
	map->x = new_x;
	map->n_move++;
	str_move = ft_itoa(map->n_move);
	mlx_put_image_to_window(data->mlx_ptr,
		data->window, map->wall_img,
		1 * SIZE, 0 * SIZE);
	mlx_put_image_to_window(data->mlx_ptr,
		data->window, map->wall_img,
		2 * SIZE, 0 * SIZE);
	mlx_string_put(data->mlx_ptr, data->window, 3, 20, 0x00ff00, "Move: ");
	mlx_string_put(data->mlx_ptr, data->window, 35, 20, 0x00ff00, str_move);
	free(str_move);
}

void	ft_move_player(t_mlx_data *data, int new_x, int new_y, t_map *map)
{
	if (new_x < 0 || new_y < 0 || new_x >= map->width || new_y >= map->height)
		return ;
	if (map->map_data[new_y][new_x] == 'E' && map->c == 0)
	{
		write(1, "You win\n", 8);
		ft_close_window(data, 0);
	}
	if (map->map_data[new_y][new_x] == '1'
	|| map->map_data[new_y][new_x] == 'E' )
		return ;
	if (map->map_data[new_y][new_x] == 'M')
	{
		write(1, "Game over\n", 10);
		ft_close_window(data, 0);
	}
	if (map->map_data[new_y][new_x] == 'C')
		map->c--;
	ft_m_player(data, new_x, new_y, map);
}

int	ft_handle_input(int key, t_mlx_data *data)
{
	t_map	*map;

	map = data->map;
	if (key == ESC)
		ft_close_window(data, 0);
	if (key == 65362 || key == UP)
		ft_move_player(data, map->x, map->y - 1, map);
	if (key == 65364 || key == DOWN)
		ft_move_player(data, map->x, map->y + 1, map);
	if (key == 65363 || key == RIGHT)
		ft_move_player(data, map->x + 1, map->y, map);
	if (key == 65361 || key == LEFT)
		ft_move_player(data, map->x - 1, map->y, map);
	return (0);
}
