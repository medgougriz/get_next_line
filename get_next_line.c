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
	char buffer[2];

	line = NULL;
	if (fd < 0)
		return(NULL);
	buffer[1] = '\0';
	bytes = read(fd, buffer, 1);
	while ((buffer[1] != '\n') && bytes > 0)
	{
		line = malloc(bytes);
	}
}
