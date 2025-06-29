/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_error_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 10:12:06 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/02/08 15:17:49 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	ft_check_wall(t_map *map)
{
	int	x;
	int	y;

	x = 0;
	while (x < map->width)
	{
		if (map->map_data[0][x] != '1'
		|| map->map_data[map->height - 1][x] != '1')
			return (0);
		x++;
	}
	y = 1;
	while (y < map->height - 1)
	{
		if (map->map_data[y][0] != '1'
		|| map->map_data[y][map->width - 1] != '1')
			return (0);
		y++;
	}
	return (1);
}

int	ft_check_components(t_map *map, char c)
{
	int	i;
	int	j;
	int	n;

	i = 0;
	n = 0;
	while (i < map->height)
	{
		j = 0;
		while (j < map->width)
		{
			if (map->map_data[i][j] == c)
				n++;
			j++;
		}
		i++;
	}
	return (n);
}

int	ft_search_valid(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (i < map->height)
	{
		j = 0;
		while (j < map->width)
		{
			if (map->map_data[i][j] != '1' && map->map_data[i][j] != 'E'
				&& map->map_data[i][j] != '0' && map->map_data[i][j] != 'C'
				&& map->map_data[i][j] != 'P' && map->map_data[i][j] != 'M')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_check_error(t_map *map)
{
	if (ft_search_valid(map) == 0)
		return (write(2, "Error\nInvalid components\n", 25), 0);
	else if (ft_check_wall(map) == 0)
		return (write(2, "Error\nInvalid map\n", 18), 0);
	else if (ft_check_components(map, 'P') > 1)
		return (write(2, "Error\nMore than one player in map\n", 34), 0);
	else if (ft_check_components(map, 'P') == 0)
		return (write(2, "Error\nThe player doesn't exist in map\n", 39), 0);
	else if (ft_check_components(map, 'E') > 1)
		return (write(2, "Error\nMore than one exit in map\n", 32), 0);
	else if (ft_check_components(map, 'E') == 0)
		return (write(2, "Error\nThe exit doesn't exist in map\n", 36), 0);
	else if (map->c < 1)
		return (write(2, "Error\nThe collectible doesn't exist in map\n", 43), 0);
	else if (ft_check_path(map) == 0)
		return (0);
	return (1);
}
