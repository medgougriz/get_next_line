/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgougriz <mgougriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 16:36:45 by mgougriz          #+#    #+#             */
/*   Updated: 2026/11/24 18:55:48 by mgougriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char *get_next_line(int fd)
{
	static char *rest;
	ssize_t	bytes;
	char *line;
	char *buffer;
	char *tmp;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return(NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (bytes > 0 && !ft_find(rest, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
		{
			if (bytes < 0)
			{
				free(buffer);
				free(rest);
				rest = NULL;
				return (NULL);
			}
			break;
		}
		buffer[bytes] = '\0';
		tmp = rest;
		rest = ft_strjoin(rest, buffer);
		free(tmp);
		if (!rest)
			break;
	}
	free(buffer);
	line = ft_strnewline(rest);
	rest = ft_newrest(rest);
	return (line);
}
