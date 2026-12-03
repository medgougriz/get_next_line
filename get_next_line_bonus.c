/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgougriz <mgougriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:08:13 by mgougriz          #+#    #+#             */
/*   Updated: 2026/12/03 21:29:29 by mgougriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strnewline(const char *s)
{
	char	*p;
	size_t	i;
	size_t	j;

	if (!s || s[0] == '\0')
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	p = malloc((i * sizeof(char)) + 1);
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

char	*ft_rest(char *s)
{
	size_t	i;
	size_t	j;
	char	*p;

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

char	*ft_free(char **pending, char **buffer)
{
	if (pending)
	{
		free(*pending);
		*pending = NULL;
	}
	if (buffer)
	{
		free(*buffer);
		*buffer = NULL;
	}
	return (NULL);
}

char	*ft_reading(int fd, char *pending)
{
	ssize_t	bytes;
	char	*buffer;
	char	*tmp;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&pending, NULL));
	bytes = 1;
	while (bytes > 0 && !ft_find(pending, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (ft_free(&pending, &buffer));
		buffer[bytes] = '\0';
		tmp = ft_strjoin(pending, buffer);
		if (!tmp)
		{
			free(buffer);
			return (ft_free(&pending, NULL));
		}
		free(pending);
		pending = tmp;
	}
	free(buffer);
	return (pending);
}

char	*get_next_line(int fd)
{
	static char	*pending[FD_MAX];
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	pending[fd] = ft_reading(fd, pending[fd]);
	if (!pending[fd])
		return (NULL);
	line = ft_strnewline(pending[fd]);
	if (!line)
		return (NULL);
	pending[fd] = ft_rest(pending[fd]);
	return (line);
}
