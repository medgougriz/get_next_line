/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgougriz <mgougriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 16:36:45 by mgougriz          #+#    #+#             */
/*   Updated: 2026/11/26 20:32:47 by mgougriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char *ft_strnewline(const char *s)
{
	char *p;
	size_t	i;
	size_t	j;

	if (!s || s[0] == '\0')
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
	{
		i++;
	}
	if (s[i] == '\n')
		i++;
	p = malloc((i * sizeof(char))+ 1);
	if (!p)
		return (NULL);
	j = 0;
	while (j < i)
	{
		p[j] = s[j];
		j++;
	}
	p[j] = '\0';
	return (p);
}

char *ft_newrest(char *s)
{
	size_t i;
	size_t j;
	char *p;

	p = NULL;
	if (!s)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	if (s[i])
	{
		p = malloc(((ft_strlen(s) - i) * sizeof(char)) + 1);
		if (p)
		{
			j = 0;
			while (s[i])
				p[j++] = s[i++];
			p[j] = '\0';
		}
	}
	free(s);
	return (p);
}

char *ft_free(char **rest, char **buffer)
{
	free(rest);
	free(buffer);
	return(NULL);
}

char *ft_rest(int fd, char *rest)
{
	ssize_t	bytes;
	char *buffer;
	char *tmp;
	
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&rest, NULL));
	bytes = 1;
	while (bytes > 0 && !ft_find(rest, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (ft_free(&rest, &buffer));
		buffer[bytes] = '\0';
		tmp = rest;
		rest = ft_strjoin(rest, buffer);
		free(tmp);
		if (!rest)
			break;
	}
	free(buffer);
	return (rest);
}

char *get_next_line(int fd)
{
	static char *rest;
	char *line;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return(NULL);
	rest = ft_rest(fd, rest);
	if (!rest)
		return(NULL);
	line = ft_strnewline(rest);
	rest = ft_newrest(rest);
	return (line);
}
