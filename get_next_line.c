/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgougriz <mgougriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 16:36:45 by mgougriz          #+#    #+#             */
/*   Updated: 2026/11/19 18:35:44 by mgougriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char *get_next_line(int fd)
{
	ssize_t	bytes;
	char *line;
	char *buffer;
	char *tmp;

	line = NULL;
	if (fd < 0)
		return(NULL);
	buffer = malloc(2);
	if (!buffer)
		return (NULL);
	buffer[1] = '\0';
	buffer[0] = '\0';
	bytes = 1;
	while ((buffer[0] != '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, 1);
		if (bytes <= 0)
		{
			if (bytes < 0)
			{
				free(line);
				line = NULL;
			}
			break;
		}
		tmp = line;
		line = ft_strjoin(line, buffer);
		free(tmp);
	}
	free(buffer);
	return (line);
}
